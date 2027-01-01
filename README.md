<p align="center">
  <img src="logo.svg" alt="c_lings2" width="480">
</p>

80 exercícios de C avançado, a continuação do
[c_lings](https://github.com/Rodrigoplima42/c_lings). Cada um é um programa quebrado ou
incompleto: você conserta, salva e vê o resultado na hora. No fim, você monta o seu próprio
`malloc`, peça por peça, e um programa de verdade roda com ele.

É para quem já conhece o básico: ponteiros, structs, `malloc`, `free` e listas ligadas.

> [!IMPORTANT]
> - **Tudo aqui foi gerado por IA:** o código, os exercícios, as soluções, as
>   dicas, a teoria, a logo e este texto, com o Claude Code, da Anthropic. Pode
>   haver erros.
> - **Só funciona em Linux.**
> - **Inspirado no [rustlings](https://github.com/rust-lang/rustlings)**, os exercícios
>   de Rust que deram origem à ideia. Este projeto não é oficial nem tem ligação
>   com ele.

## O que instalar

| Programa | Para quê | Confira com |
|----------|----------|-------------|
| **GCC 13** ou mais novo | compila os exercícios | `gcc --version` |
| **Python 3.12** ou mais novo | faz o programa do curso funcionar | `python3 --version` |

No Fedora:

```sh
sudo dnf install gcc python3
```

Em outra distribuição, instale os mesmos programas pelo gerenciador de pacotes e
confira a versão. Se a de lá for mais antiga, veja [como instalar a nova](https://gcc.gnu.org/).
Não há mais nenhuma dependência.

## Como usar

```sh
git clone https://github.com/Rodrigoplima42/c_lings2.git
cd c_lings2
./c_lings2
```

Deixe o programa aberto em um terminal e edite, no seu editor, o arquivo que
ele indicar dentro de `exercicios/`. A cada vez que você salva, ele compila e
roda de novo.

A pasta `exercicios/` é criada na primeira vez que você roda. Ela e o seu
progresso ficam só no seu computador: o git ignora os dois.

| Tecla | O que faz |
|-------|-----------|
| `d` | **Dica.** Explica em português o erro atual e mostra uma dica. Aperte de novo para a próxima, cada vez mais direta |
| `e` | **Teoria.** Explica o que está por trás do exercício, com outro exemplo e os enganos mais comuns. Aperte de novo para voltar |
| `n` | Vai para o próximo, depois que o exercício passa |
| `p` | Pula o exercício e deixa para depois |
| `l` | Mostra o progresso e permite ir para qualquer exercício |
| `r` | Recomeça o exercício do zero (pede confirmação) |
| `t` | Reseta tudo: devolve todos os exercícios ao original e zera o progresso (pede para digitar `sim`) |
| `s` | Sai. O progresso fica salvo |

Também há comandos avulsos, como `./c_lings2 rodar 12`, `./c_lings2 dica 12` e
`./c_lings2 teoria 12`. Veja todos com `./c_lings2 ajuda`.

## Temas

| Exercícios | Tema |
|-----------|------|
| 1 a 8 | Ponteiros a fundo: `const`, funções em arrays, `void *`, ponteiro de ponteiro |
| 9 a 16 | Comportamento indefinido: o que parece funcionar e quebra com `-O2` |
| 17 a 25 | Memória: alinhamento, arena, pool, contagem de referências |
| 26 a 34 | Estruturas de dados: vetor, tabela hash, árvore, heap, lista intrusiva |
| 35 a 40 | Macros e C moderno: X-macros, `_Generic`, `_Static_assert` |
| 41 a 46 | Vários arquivos: `.h`, `extern`, `static`, tipos opacos, como o make decide |
| 47 a 56 | Linux: `open`, `fork`, `exec`, pipes, sinais, `mmap` |
| 57 a 64 | Threads: mutex, deadlock, condição, atômicos |
| 65 a 68 | Rede: ordem dos bytes, servidor, mensagens, HTTP |
| 69 a 80 | Projeto final: o seu próprio `malloc` |

## O que ele reprova além do normal

- **Avisos reprovam.** Os que importam contam como erro.
- **Memória é vigiada.** `malloc` sem `free`, uso depois do `free` e acesso fora
  do bloco derrubam o programa, com a linha do problema.
- **Comportamento indefinido também derruba**, como uma conta que não cabe em
  um `int`, ou um `memcpy` entre trechos que se sobrepõem.
- **Processos têm limite.** Um exercício pode criar até 40 processos, e o `kill`
  só alcança os do próprio exercício. Um `fork` em laço não trava o computador.

Ele não pega tudo. Um acesso além do fim de um array comum, dentro de uma função
que o recebeu, pode não ser percebido, e uma corrida entre threads só aparece
quando acontece.

Os exercícios 52, 54, 60 e 61 ficam parados por 5 segundos antes de reprovar. É
de propósito: o defeito deles é justamente esperar para sempre.

Os exercícios de 41 a 45 têm vários arquivos dentro de um só, separados por linhas
`// ===== nome.c =====`. O c_lings2 os separa e compila cada um. Um editor com
clangd pode sublinhar coisas neles que não são erros.

## Como mexer no conteúdo

- `conteudo/originais`: os exercícios como o aluno os recebe. São copiados para
  `exercicios/`, e só o que ainda não existe lá é copiado.
- `conteudo/solucoes`: uma solução para cada exercício.
- `conteudo/dicas`: as dicas, da mais leve à mais direta, separadas por `~`.
- `conteudo/teoria`: a teoria de cada exercício. A primeira linha é o título, e as
  linhas recuadas com 4 espaços são código.
- `lib/teste.h`: as verificações que os exercícios usam.
- `lib/vigia.c`: fica no lugar do `malloc`, do `fork` e de outras funções, e conta o
  que derrubou o programa e em que linha.
- `src/explicador.py`: a explicação de cada erro.
- `compile_flags.txt`: diz ao editor (clangd) onde está o `teste.h`.
- `logo.svg` e `icone.svg`: a logo, com e sem o nome.

A ordem é a do nome dos arquivos. No cabeçalho de um exercício, o bloco
`// Saída esperada:` é comparado com o que o programa imprime, o bloco
`// Entrada do programa:` é o que ele recebe como se fosse digitado, e a linha
`// Opções do gcc:` acrescenta opções ao compilar.

Depois de mudar algo, rode `./c_lings2 validar`, ou `./c_lings2 validar 12 13`
para conferir só alguns: ele confere se todo original falha, se toda solução
passa, se todo erro tem explicação e se nenhuma teoria está faltando.

## Licença

[MIT](LICENSE). Você pode usar, modificar e distribuir à vontade, mantendo o aviso
da licença. O projeto é entregue como está, sem nenhuma garantia, e o autor não
se responsabiliza por problemas causados pelo uso.
