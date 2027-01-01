"""Compila e roda os exercícios em uma pasta temporária."""

import os
import re
import select
import signal
import subprocess
import tempfile
import time
from dataclasses import dataclass, field
from enum import Enum, auto
from pathlib import Path

LIMITE_COMPILADOR = 60  # segundos
LIMITE_PROGRAMA = 5
LIMITE_SAIDA = 50_000  # bytes
MARCA_DO_VIGIA = "\x01"

OPCOES = [
    "-std=gnu17", "-g", "-Og", "-fno-pie",
    # Um aviso do gcc quase sempre é um erro de verdade, então aqui ele reprova. Ficam de fora os que
    # só atrapalhariam quem ainda está no meio do exercício.
    "-Wall", "-Werror", "-Wno-unused", "-Wunused-value", "-Wno-unused-result",
    # Comportamento indefinido chama o vigia, que faz o papel da biblioteca libubsan. Ponteiro nulo e
    # divisão por zero já caem sozinhos, com um sinal que diz qual dos dois foi. O alinhamento fica de
    # fora porque o vigia encosta cada malloc no fim exato da página.
    "-fsanitize=undefined", "-fno-sanitize-recover=undefined",
    "-fno-sanitize=null,integer-divide-by-zero,alignment,nonnull-attribute,returns-nonnull-attribute",
    # strcpy, snprintf e outras conferem o tamanho do destino.
    "-U_FORTIFY_SOURCE", "-D_FORTIFY_SOURCE=2", "-fstack-protector-all",
    # Variável sem valor inicial sempre com o mesmo lixo, e nunca com um zero que esconde o erro.
    "-ftrivial-auto-var-init=pattern",
    # Sem isto, o gcc poderia tirar do programa um malloc que nunca é usado, e o vazamento com ele.
    "-fno-builtin-malloc", "-fno-builtin-calloc", "-fno-builtin-realloc", "-fno-builtin-free",
    "-fno-builtin-memcpy", "-pthread",
    "-fdiagnostics-plain-output",
]  # fmt: skip
VIGIADAS = [
    "malloc", "free", "calloc", "realloc", "strdup", "strndup", "getline", "fopen", "fclose",
    "memcpy", "__memcpy_chk", "fork", "kill",
]  # fmt: skip

# Um exercício pode ter vários arquivos dentro dele, cada um depois de uma linha destas.
PEDACO = re.compile(r"^// ===== (\S+) =====$")

DIAGNOSTICO = re.compile(r"^(.+?):(\d+)(?::(\d+))?: (fatal error|error|note): (.*)$")
ORIGEM = re.compile(r"^ +inlined from '.*' at (.+?):(\d+):(\d+)[:,]$")
LIGADOR = re.compile(r"^(?:.*?: )?([^:]+):(\d+):\(.*?\): ((?:undefined|multiple) .*)$")
LIGADOR_SEM_LINHA = re.compile(r"^.*: ((?:undefined|multiple) (?:reference|definition) .*)$")
REPETIDA = re.compile(r"(multiple definition of '.*?'); [^:]+:(.+):(\d+): first defined here$")
NOME_DO_AVISO = re.compile(r" \[-(?:Werror=|W|f)([a-z0-9+-]+)=?\]$")


class Situacao(Enum):
    PASSOU = auto()
    NAO_COMPILA = auto()
    CAIU = auto()  # o vigia, ou o próprio sistema, derrubou o programa
    FALHOU = auto()  # uma verificação do teste.h não bateu
    CODIGO_DE_ERRO = auto()  # o main devolveu algo diferente de 0
    SAIDA_DIFERENTE = auto()
    NAO_TERMINA = auto()


@dataclass
class Erro:
    """Um problema em um ponto do exercício. A linha é 0 quando não é de nenhuma específica."""

    mensagem: str
    linha: int = 0
    coluna: int = 0
    trecho: str = ""
    codigo: str = ""  # o nome do aviso do gcc ou o código que o vigia deu à queda


@dataclass
class Resultado:
    situacao: Situacao
    saida: str = ""
    esperada: str = ""
    erros: list = field(default_factory=list)
    codigo: int = 0

    @property
    def passou(self):
        return self.situacao is Situacao.PASSOU

    @property
    def erro(self):
        """O primeiro. Os seguintes, em geral, são consequência dele."""
        return self.erros[0] if self.erros else None


def avaliar(exercicio, fonte):
    """A fonte é o arquivo do aluno, o original ou a solução do exercício."""
    with tempfile.TemporaryDirectory(prefix="c_lings2-") as pasta:
        programa = Path(pasta, "programa")
        opcoes = [*OPCOES, *exercicio.opcoes, f"-I{exercicio.raiz / 'lib'}"]
        partes = _separar(fonte, Path(pasta))
        objetos = [Path(pasta, f"parte{i}.o") for i in range(len(partes))]
        compilar = [["gcc", *opcoes, "-c", parte, "-o", objeto] for parte, objeto in zip(partes, objetos)]
        # Separado porque, com o -fsanitize, o gcc pediria a libubsan na hora de ligar.
        vigia = exercicio.raiz / ".cache" / "vigia.o"
        trocas = "-Wl," + ",".join(f"--wrap={nome}" for nome in VIGIADAS)
        ligar = ["gcc", "-no-pie", "-pthread", *objetos, vigia, trocas, "-o", programa, "-lm"]
        for comando in (*compilar, ligar):
            feito = subprocess.run(
                comando, capture_output=True, text=True, errors="replace", env=_ambiente(), timeout=LIMITE_COMPILADOR
            )
            if feito.returncode != 0:
                return Resultado(Situacao.NAO_COMPILA, erros=_ler_erros(feito.stderr, fonte))

        # Os arquivos que o exercício cria ficam em uma pasta só dele, que some no fim.
        trabalho = Path(pasta, "trabalho")
        trabalho.mkdir()
        saida, codigo = _rodar(programa, exercicio.entrada, trabalho)
        if codigo is None:
            return Resultado(Situacao.NAO_TERMINA, _normalizar(saida))
        saida, queda = _ler_queda(saida, codigo, fonte, programa)

    saida = _normalizar(saida)
    if queda:
        return Resultado(Situacao.CAIU, saida, erros=[queda])
    if codigo != 0:
        falhou = any(linha.startswith("✗ ") for linha in saida.split("\n"))
        return Resultado(Situacao.FALHOU if falhou else Situacao.CODIGO_DE_ERRO, saida, codigo=codigo)
    esperada = exercicio.saida_esperada
    if esperada is not None and _normalizar(esperada) != saida:
        return Resultado(Situacao.SAIDA_DIFERENTE, saida, _normalizar(esperada))
    return Resultado(Situacao.PASSOU, saida)


def _separar(fonte, pasta):
    """Os .c a compilar. Se o exercício tem vários arquivos, cria cada um na pasta temporária.

    O #line faz o gcc falar sempre do arquivo do aluno, com a linha certa."""
    linhas = fonte.read_text(encoding="utf-8", errors="replace").splitlines()
    inicios = [i for i, linha in enumerate(linhas) if PEDACO.match(linha)]
    if not inicios:
        return [fonte]
    partes = []
    for inicio, fim in zip(inicios, [*inicios[1:], len(linhas)]):
        arquivo = pasta / Path(PEDACO.match(linhas[inicio])[1]).name
        corpo = "\n".join(linhas[inicio + 1 : fim])
        arquivo.write_text(f'#line {inicio + 2} "{fonte}"\n{corpo}\n', encoding="utf-8")
        if arquivo.suffix == ".c":
            partes.append(arquivo)
    return partes


def _ambiente():
    """Mensagens em inglês, para o explicador reconhecê-las."""
    return {**os.environ, "LC_ALL": "C.UTF-8", "LANGUAGE": ""}


def _ler_erros(saida, fonte):
    """Os erros do gcc e do ligador, com a linha do exercício em que cada um está."""
    for aspas in "‘’`":
        saida = saida.replace(aspas, "'")
    codigo = fonte.read_text(encoding="utf-8", errors="replace").splitlines()
    erros = []
    origem = 0, 0  # onde o exercício chamou a função da biblioteca em que está o erro
    for linha in saida.splitlines():
        if m := ORIGEM.match(linha):
            if m[1] == str(fonte):
                origem = int(m[2]), int(m[3])
        elif m := DIAGNOSTICO.match(linha):
            if m[4] == "note":
                # Erro dentro de uma macro do sistema: a nota é a que cita o exercício.
                if m[1] == str(fonte) and erros and not erros[-1].linha:
                    erros[-1].linha, erros[-1].coluna = int(m[2]), int(m[3] or 0)
                continue
            erro = Erro(m[5].replace("__builtin___", "").replace("__builtin_", "").replace("_chk'", "'"))
            erro.linha, erro.coluna = (int(m[2]), int(m[3] or 0)) if m[1] == str(fonte) else origem
            origem = 0, 0
            if aviso := NOME_DO_AVISO.search(erro.mensagem):
                erro.codigo = aviso[1]
                erro.mensagem = erro.mensagem[: aviso.start()]
            erros.append(erro)
        elif m := REPETIDA.search(linha):
            erros.append(Erro(m[1], int(m[3]) if m[2] == str(fonte) else 0))
        elif m := LIGADOR.match(linha):
            erros.append(Erro(m[3], int(m[2]) if m[1] == str(fonte) else 0))
        elif m := LIGADOR_SEM_LINHA.match(linha):
            erros.append(Erro(m[1]))
    for erro in erros:
        erro.trecho = codigo[erro.linha - 1] if 1 <= erro.linha <= len(codigo) else ""
    return erros or [Erro(saida.strip())]


def _rodar(programa, entrada, pasta):
    """Devolve a saída e o código com que terminou, ou None no lugar dele se precisou ser encerrado."""
    processo = subprocess.Popen(
        [programa],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.STDOUT,
        cwd=pasta,
        start_new_session=True,  # um grupo só dele, para encerrar também os filhos que ele criar
        # A libc escreve o motivo de um abort no terminal; assim, escreve na saída de erros.
        env={**_ambiente(), "LIBC_FATAL_STDERR_": "1"},
    )
    with processo:
        try:
            processo.stdin.write(entrada.encode())
            processo.stdin.close()
        except BrokenPipeError:
            pass  # terminou sem ler o que tinha para ler, e tudo bem

        saida = b""
        prazo = time.monotonic() + LIMITE_PROGRAMA
        try:
            while len(saida) <= LIMITE_SAIDA:
                pronto, _, _ = select.select([processo.stdout], [], [], max(0, prazo - time.monotonic()))
                pedaco = os.read(processo.stdout.fileno(), 65536) if pronto else None
                if pedaco == b"":
                    return saida.decode(errors="replace"), processo.wait(max(0.1, prazo - time.monotonic()))
                if pedaco is None:
                    break
                saida += pedaco
        except subprocess.TimeoutExpired:
            pass
        finally:
            if processo.returncode is None:
                os.killpg(processo.pid, signal.SIGKILL)
    return saida.decode(errors="replace"), None


def _ler_queda(saida, codigo, fonte, programa):
    """Separa da saída o aviso que o vigia deixa quando o programa cai (veja lib/vigia.c)."""
    saida, marca, aviso = saida.partition(MARCA_DO_VIGIA)
    if not marca:
        return saida, Erro(f"o programa foi encerrado pelo sinal {-codigo}", codigo="sinal") if codigo < 0 else None
    nome, detalhe, enderecos, depois = f"{aviso}\n\n\n".split("\n", 3)
    saida += depois.partition(MARCA_DO_VIGIA)[0]  # quem caiu pode ter sido um filho, e o pai seguiu
    if nome == "abortado":
        # A própria biblioteca conferiu alguma coisa, escreveu o motivo e abortou.
        if m := re.search(r"^.*Assertion [`'](.*)' failed\.$\n?", saida, re.MULTILINE):
            nome, detalhe = "assert", f"o assert não é verdadeiro: {m[1]}"
        elif m := re.search(r"^\*\*\* (buffer overflow|stack smashing) detected \*\*\*.*$\n?", saida, re.MULTILINE):
            nome, detalhe = "estouro", "algo foi escrito além do fim de um array"
        if m:
            saida = saida[: m.start()] + saida[m.end() :]
    linha = _achar_linha(enderecos.split(), fonte, programa)
    codigo_fonte = fonte.read_text(encoding="utf-8", errors="replace").splitlines()
    return saida, Erro(detalhe, linha, 0, codigo_fonte[linha - 1] if linha else "", nome)


def _achar_linha(enderecos, fonte, programa):
    """A primeira linha do exercício entre as chamadas que levaram à queda, ou 0."""
    # São endereços de retorno: a chamada está um passo antes.
    chamadas = [hex(int(endereco, 16) - 1) for endereco in enderecos if endereco != "(nil)"]
    lido = subprocess.run(["addr2line", "-i", "-e", programa, *chamadas], capture_output=True, text=True)
    achada = re.search(rf"^{re.escape(str(fonte))}:(\d+)", lido.stdout, re.MULTILINE)
    return int(achada[1]) if achada else 0


def _normalizar(texto):
    """Ignora espaços no fim das linhas e linhas em branco no fim do texto."""
    return "\n".join(linha.rstrip() for linha in texto.split("\n")).rstrip()
