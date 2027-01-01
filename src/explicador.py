"""Explica em português, sem jargão, o que cada erro do gcc e cada queda querem dizer."""

from executor import Situacao


def explicar(resultado):
    """A explicação do erro, ou None se não houver uma."""
    match resultado.situacao:
        case Situacao.NAO_COMPILA:
            return _explicar_erro(_causa_provavel(resultado.erros))
        case Situacao.CAIU:
            return _procurar(QUEDAS, lambda nome: nome == resultado.erro.codigo)
        case Situacao.CODIGO_DE_ERRO:
            return CODIGO_DE_ERRO
        case Situacao.NAO_TERMINA:
            return NAO_TERMINA
    return None


def _causa_provavel(erros):
    """É o primeiro erro, a não ser que haja um símbolo errado na mesma linha: aí ele é consequência."""
    primeiro = erros[0]
    return next((e for e in erros if e.linha == primeiro.linha and e.mensagem.startswith("expected")), primeiro)


def _explicar_erro(erro):
    if texto := _procurar(AVISOS, lambda nome: nome == erro.codigo):
        return texto
    if texto := _procurar(MENSAGENS, lambda trecho: trecho in erro.mensagem):
        return texto
    return AVISO_QUALQUER.strip() if erro.codigo else None


def _procurar(tabela, serve):
    return next((explicacao.strip() for chave, explicacao in tabela if serve(chave)), None)


NAO_TERMINA = """
O programa não parou sozinho e precisei encerrá-lo. Ou há um laço cuja condição nunca fica falsa, ou ele
ficou esperando algo que nunca vem: um mutex que ninguém solta, um pipe que ninguém fecha, um filho que
não acaba.
""".strip()

CODIGO_DE_ERRO = """
O número que o main devolve diz ao sistema se deu tudo certo: 0 quer dizer que sim, e qualquer
outro, que não. Confira o return do main e os exit.
""".strip()

AVISO_QUALQUER = """
Isto é um aviso: o gcc aceitaria o código, mas achou algo suspeito nesta linha. Aqui no c_lings2 os
avisos também reprovam, porque quase sempre apontam um erro de verdade.
"""

TIPOS_NAO_COMBINAM = """
Os tipos não combinam: um valor de um tipo foi parar onde o C esperava outro. Em geral falta um &,
que pega o endereço, ou um *, que chega ao valor.
"""
PONTEIRO_E_NUMERO = """
Um ponteiro guarda um endereço, e um int guarda um número: um não serve no lugar do outro. Use &
para pegar o endereço de uma variável, e * para chegar ao valor que está nele. Um texto entre aspas
duplas também é um ponteiro; para um caractere só, use aspas simples.
"""
NOME_DESCONHECIDO = """
O C não conhece esse nome neste ponto. Causas comuns: foi digitado diferente (maiúsculas e minúsculas
contam), só é declarado mais abaixo ou só existe dentro de outro bloco { }.
"""
FUNCAO_DESCONHECIDA = """
O C lê o arquivo de cima para baixo, e chegou a esta chamada sem conhecer a função. Se ela é sua,
escreva-a antes ou ponha o protótipo dela no alto do arquivo. Se é da biblioteca, falta o #include.
"""
JA_EXISTE = """
Já existe algo com esse nome neste mesmo lugar. Para mudar o valor de uma variável, não repita o
tipo.
"""
SEM_VALOR = """
A variável foi criada sem nenhum valor e já está sendo lida. O C não começa em zero sozinho: o que
está lá é lixo.
"""
FUNCAO_ACABOU = """
As variáveis de uma função somem quando ela termina. Quem recebesse esse endereço ficaria apontando
para algo que não existe mais.
"""
MEMORIA_DEVOLVIDA = """
Essa memória já foi devolvida com free, e não pode mais ser usada. O último uso tem que vir antes do
free. Depois de um realloc, o endereço antigo também não vale mais. Com um arquivo é igual: o fclose
vem por último.
"""
SO_O_QUE_VEIO_DE_MALLOC = """
Só dá para usar free no que veio de malloc, calloc, realloc ou strdup, e com o mesmo endereço que
eles devolveram. As variáveis comuns somem sozinhas.
"""
FORMATO = """
O texto do printf ou do scanf e os valores que vêm depois não combinam. Cada tipo tem o seu código:
%d para int, %ld para long, %zu para size_t, %f para double, %c para char e %s para texto. No scanf,
cada variável vai com &, um double é %lf, e um texto vai sem &.
"""
FORA_DO_ARRAY = """
Essa posição não existe. As posições começam em 0, então a última é o tamanho menos 1.
"""
NAO_CABE = """
O texto não cabe no array de destino. Conte também o '\\0' que marca o fim: "gato" ocupa 5 posições.
"""
NULO = """
Você usou um ponteiro que vale NULL, ou seja, que não aponta para nada. Confira antes de usar.
Funções como fopen, malloc e strchr devolvem NULL quando não conseguem ou não acham.
"""
COMPARACAO_DE_TEXTOS = """
Entre dois textos, == compara os endereços, e não as letras. Para comparar o conteúdo, use strcmp,
que devolve 0 quando são iguais.
"""
FALTA_PEDACO = """
O código compilou, mas na hora de juntar as partes faltou uma. Essa função foi anunciada e usada, só
que ninguém escreveu o corpo dela. Confira também a grafia.
"""

# Avisos do gcc que aqui reprovam, pelo nome da opção.
AVISOS = [
    (
        "strict-aliasing",
        """
O código lê um valor por um ponteiro de outro tipo. O C não permite, e com -O2 o gcc conta com isso: o
resultado pode sair errado. Para olhar os mesmos bytes como outro tipo, copie-os com memcpy.
""",
    ),
    ("uninitialized", SEM_VALOR),
    ("maybe-uninitialized", SEM_VALOR),
    ("format", FORMATO),
    ("format-extra-args", FORMATO),
    ("format-zero-length", FORMATO),
    (
        "format-security",
        """
O primeiro argumento do printf deve ser um texto fixo. Se o texto vem de uma variável, um % dentro
dele viraria um código. Use printf("%s", texto).
""",
    ),
    ("format-overflow", NAO_CABE),
    ("stringop-overflow", NAO_CABE),
    (
        "format-truncation",
        """
O texto pode não caber no destino, e o fim dele seria cortado. Aumente o array, contando o '\\0'.
""",
    ),
    (
        "stringop-truncation",
        """
O strncpy não põe o '\\0' no fim quando o texto não cabe. Deixe espaço para ele e ponha-o você mesmo,
ou use snprintf, que sempre o põe.
""",
    ),
    (
        "sizeof-pointer-memaccess",
        """
O sizeof de um ponteiro é o tamanho do endereço, e não o do que está nele. Use sizeof *ponteiro, ou o
tamanho de verdade.
""",
    ),
    (
        "sizeof-array-argument",
        """
Um array que chega como parâmetro é só um ponteiro, então sizeof dá o tamanho do endereço. A função
precisa receber a quantidade em outro parâmetro.
""",
    ),
    (
        "sizeof-pointer-div",
        """
Isto é um ponteiro, e não um array, então a conta do sizeof não dá a quantidade de itens. Ela precisa
vir de outro lugar.
""",
    ),
    (
        "overflow",
        """
O número não cabe no tipo da variável. Um int vai até cerca de 2 bilhões, e um char, até 127.
""",
    ),
    (
        "parentheses",
        """
O compilador desconfiou desta condição. O caso típico é usar =, que guarda um valor, onde deveria
estar ==, que compara. Ao misturar && com ||, ou contas com &, ponha parênteses.
""",
    ),
    ("address", COMPARACAO_DE_TEXTOS),
    ("string-compare", COMPARACAO_DE_TEXTOS),
    (
        "misleading-indentation",
        """
O recuo faz parecer que mais de uma linha pertence ao if (ou ao laço), mas sem chaves só a primeira
pertence.
""",
    ),
    (
        "return-type",
        """
A função prometeu devolver um valor, mas há um caminho que chega ao fim sem passar por um return.
""",
    ),
    (
        "return-mismatch",
        """
O return não combina com o tipo de retorno da função. Uma função void não devolve valor, e as outras
sempre devolvem.
""",
    ),
    ("return-local-addr", FUNCAO_ACABOU),
    ("dangling-pointer", FUNCAO_ACABOU),
    (
        "switch",
        """
O switch não trata todas as opções do enum. A mensagem diz qual ficou de fora.
""",
    ),
    (
        "unused-value",
        """
Essa conta é feita e o resultado é jogado fora. Talvez você quisesse guardar o valor (=), imprimir ou
chamar uma função. Em *p++, quem anda é o ponteiro; para somar no valor, use (*p)++.
""",
    ),
    (
        "infinite-recursion",
        """
Essa função chama a si mesma em todos os caminhos, então nunca terminaria. Falta um caso que devolva
um valor sem chamar de novo.
""",
    ),
    ("use-after-free", MEMORIA_DEVOLVIDA),
    ("free-nonheap-object", SO_O_QUE_VEIO_DE_MALLOC),
    ("array-bounds", FORA_DO_ARRAY),
    (
        "array-parameter",
        """
O tamanho do array não é o mesmo na declaração e no corpo da função.
""",
    ),
    ("nonnull", NULO),
    (
        "div-by-zero",
        """
Não dá para dividir um número inteiro por zero.
""",
    ),
    ("int-conversion", PONTEIRO_E_NUMERO),
    ("incompatible-pointer-types", TIPOS_NAO_COMBINAM),
    ("implicit-function-declaration", FUNCAO_DESCONHECIDA),
    (
        "implicit-int",
        """
Falta o tipo. Em C, toda variável, todo parâmetro e toda função dizem de que tipo são.
""",
    ),
    (
        "discarded-qualifiers",
        """
O valor é const, ou seja, prometeu não mudar, e está indo para um lugar que poderia mudá-lo. Se esse
lugar só lê, ponha const nele também.
""",
    ),
    (
        "sequence-point",
        """
A mesma variável é mudada e usada na mesma instrução, e o C não diz o que acontece antes. Separe em
duas linhas.
""",
    ),
    (
        "char-subscripts",
        """
Um char pode ser negativo, e como posição de um array isso seria um desastre. Converta-o antes para
unsigned char.
""",
    ),
    (
        "multichar",
        """
Entre aspas simples cabe um caractere só. Para um texto, use aspas duplas.
""",
    ),
    (
        "missing-braces",
        """
Faltam chaves em volta de cada linha dos valores iniciais.
""",
    ),
    (
        "comment",
        """
Há um comentário aberto dentro de outro. Um /* vai até o primeiro */ que aparecer.
""",
    ),
    (
        "alloc-size",
        """
O malloc pediu menos memória do que o tipo ocupa. Use sizeof para não ter que saber o tamanho.
""",
    ),
]

# Trechos das mensagens do gcc. Vale o primeiro que aparecer, então os específicos vêm antes.
MENSAGENS = [
    (
        "not compatible with any association",
        """
O _Generic escolhe pelo tipo do valor, e nenhuma linha da lista serve para este. Acrescente o tipo, ou uma
linha com default.
""",
    ),
    (
        "static assertion failed",
        """
O _Static_assert confere algo na hora de compilar, e o que ele esperava não é verdade. O texto entre aspas
diz o quê.
""",
    ),
    (
        "incomplete typedef",
        """
O C sabe que esse tipo existe, mas não conhece os campos dele: só viu a declaração, sem as chaves. Quando é
de propósito, o módulo oferece funções para usar o que está lá dentro.
""",
    ),
    (
        "as array of functions",
        """
Não existe array de funções, só de ponteiros para função. Ponha o * e o nome entre parênteses, como em
int (*contas[])(int).
""",
    ),
    # Escrita
    (
        "expected ';'",
        """
O C esperava que a instrução acabasse aqui. Quase sempre falta um ponto e vírgula, e às vezes no fim
da linha de cima. A definição de um struct também termina com um: };
""",
    ),
    (
        "expected declaration or statement at end of input",
        """
O arquivo acabou antes da hora. Quase sempre falta fechar uma chave }.
""",
    ),
    (
        "expected identifier or '(' before",
        """
Há código solto fora de uma função, ou falta um nome. Veja se não sobra uma chave } ou um ponto e
vírgula um pouco antes.
""",
    ),
    (
        "missing terminating",
        """
Umas aspas foram abertas e não foram fechadas na mesma linha.
""",
    ),
    (
        "unterminated comment",
        """
Um comentário foi aberto com /* e nunca foi fechado com */, então o resto do arquivo virou parte dele.
""",
    ),
    (
        "extended character",
        """
Há um símbolo que o C não entende, como aspas curvas copiadas de um site.
""",
    ),
    (
        "stray '",
        """
Há um símbolo que o C não entende neste lugar. Pode ser um caractere copiado de um site ou um # ou \\
fora do lugar.
""",
    ),
    (
        "'else' without a previous 'if'",
        """
Esse else ficou sem par. Veja se as chaves do if fecham no lugar certo e se não há um ponto e vírgula
logo depois da condição.
""",
    ),
    (
        "statement not within",
        """
break e continue só valem dentro de um laço, e o break, também em um switch.
""",
    ),
    (
        "case label does not reduce to an integer constant",
        """
Um case só aceita um valor fixo e inteiro: um número, um caractere, uma opção de enum ou um #define.
""",
    ),
    (
        "duplicate case value",
        """
Dois case do mesmo switch têm o mesmo valor.
""",
    ),
    (
        "No such file or directory",
        """
Não existe nada com esse nome para incluir. Confira a grafia do #include.
""",
    ),
    (
        "#error",
        """
O próprio código pediu para parar aqui, com um #error. A mensagem diz por quê.
""",
    ),
    (
        "without '#if'",
        """
Esse #endif, #else ou #elif não tem um #if, #ifdef ou #ifndef antes dele.
""",
    ),
    (
        "unterminated #",
        """
Um #if, #ifdef ou #ifndef foi aberto e nunca foi fechado com #endif.
""",
    ),
    # Nomes
    ("undeclared", NOME_DESCONHECIDO),
    (
        "unknown type name",
        """
O C esperava um tipo e achou um nome que não conhece. Pode ser um erro de grafia, a falta da palavra
struct na frente ou de um #include.
""",
    ),
    ("redeclaration of", JA_EXISTE),
    ("redefinition of", JA_EXISTE),
    (
        "conflicting types for",
        """
A mesma função aparece duas vezes com tipos diferentes. O protótipo e o corpo precisam ter os mesmos
tipos, na mesma ordem.
""",
    ),
    (
        "has no member named",
        """
Esse struct não tem nenhum campo com esse nome. Confira a grafia na definição dele.
""",
    ),
    (
        "invalid use of undefined type",
        """
O C ainda não sabe o que há dentro desse struct. A definição dele precisa vir antes.
""",
    ),
    (
        "has incomplete type",
        """
O C ainda não sabe o tamanho desse tipo. A definição completa precisa vir antes do uso. Um struct não
pode conter ele mesmo, só um ponteiro para outro igual.
""",
    ),
    (
        "storage size of",
        """
O C ainda não sabe o tamanho desse tipo. A definição completa precisa vir antes do uso.
""",
    ),
    (
        "array size missing",
        """
Sem valores iniciais, o array precisa dizer entre os colchetes quantos itens tem.
""",
    ),
    # Valores e tipos
    (
        "read-only",
        """
Isso é const: recebe um valor ao nascer e nunca mais muda.
""",
    ),
    (
        "assignment to expression with array type",
        """
Um array não recebe outro com =. Copie item por item, use memcpy ou, se for um texto, strcpy ou
snprintf.
""",
    ),
    (
        "lvalue required",
        """
Aqui precisa estar algo que ocupe um lugar na memória, como uma variável, e não o resultado de uma
conta. Um #define também não pode mudar de valor.
""",
    ),
    (
        "*)&",  # '(Item *)&itens' is a pointer; did you mean to use '->'?
        """
Isso é um array de structs, e quem tem campos é cada item dele. Escolha antes a posição:
lista[i].campo
""",
    ),
    (
        "is a pointer; did you mean to use '->'",
        """
Isso é um ponteiro para o struct, e não o struct. Para chegar ao campo, use -> no lugar do ponto.
""",
    ),
    (
        "invalid type argument of '->'",
        """
Isso é o próprio struct, e não um ponteiro para ele. Use ponto no lugar da seta.
""",
    ),
    (
        "request for member",
        """
O ponto e a seta servem para chegar ao campo de um struct, e isso não é um struct.
""",
    ),
    (
        "excess elements",
        """
Há mais valores iniciais do que lugares para eles. Confira o tamanho do array, ou os campos do struct.
""",
    ),
    (
        "'void *' pointer",
        """
Um void * é um endereço sem tipo, então o C não sabe o que há nele. Converta-o antes para o tipo certo,
como em *(const int *)p.
""",
    ),
    (
        "invalid type argument of unary '*'",
        """
O * serve para chegar ao valor de um ponteiro, e isso não é um ponteiro.
""",
    ),
    (
        "subscripted value is neither array nor pointer",
        """
Os colchetes servem para arrays e ponteiros, e isso não é nenhum dos dois.
""",
    ),
    (
        "invalid operands to binary",
        """
Esse operador não funciona com esses tipos. Dois structs não são comparados com ==, textos não são
somados com +, e % só aceita inteiros.
""",
    ),
    ("incompatible types", TIPOS_NAO_COMBINAM),
    ("incompatible type for argument", TIPOS_NAO_COMBINAM),
    ("used where scalar is required", TIPOS_NAO_COMBINAM),
    ("without a cast", PONTEIRO_E_NUMERO),
    # Funções
    (
        "too many arguments",
        """
Você passou mais argumentos do que a função recebe.
""",
    ),
    (
        "too few arguments",
        """
Faltou passar algum argumento que a função pede.
""",
    ),
    (
        "void value not ignored",
        """
Você está usando o resultado de uma função void, ou seja, que não devolve nada.
""",
    ),
    (
        "invalid use of void expression",
        """
Você está usando o resultado de uma função void, ou seja, que não devolve nada.
""",
    ),
    (
        "is not a function or function pointer",
        """
Isso está sendo chamado com parênteses, mas não é uma função. Pode haver uma variável com o mesmo nome.
""",
    ),
    (
        "arguments, but takes just",
        """
Você passou mais argumentos do que a macro recebe.
""",
    ),
    (
        "arguments, but only",
        """
Faltou passar algum argumento que a macro pede.
""",
    ),
    # Ligador
    (
        "undefined reference to 'main'",
        """
Todo programa precisa de uma função main, e não há nenhuma.
""",
    ),
    ("undefined reference", FALTA_PEDACO),
    (
        "multiple definition",
        """
A mesma função, ou a mesma variável, foi criada em mais de um arquivo. Só um pode criá-la: os outros apenas
avisam que ela existe. Se ela é só do próprio arquivo, falta um static.
""",
    ),
    (
        "expected expression before '{'",
        """
Uma lista de valores entre chaves só serve na linha em que o array ou o struct é criado. Depois disso,
mude cada item ou campo separadamente.
""",
    ),
    # Se nada acima serviu
    (
        "expected",
        """
O compilador esperava outro símbolo nesse ponto. Olhe um pouco antes de onde ele aponta: costuma
faltar ou sobrar algo como ; ) } ou um nome.
""",
    ),
]

# Os nomes vêm de lib/vigia.c e de _ler_queda, em executor.py.
QUEDAS = [
    (
        "sobreposicao",
        """
O memcpy pode copiar em qualquer ordem, e supõe que a origem e o destino não têm nenhum byte em comum. Se
têm, ele pode estragar a origem antes de lê-la.
""",
    ),
    (
        "desalinhado",
        """
Cada tipo só pode ficar em endereços múltiplos de um número: 4 para um int, 8 para um double ou um ponteiro.
Fora deles, o resultado não é definido: alguns processadores ficam mais lentos, e outros derrubam o programa.
""",
    ),
    (
        "filhos-demais",
        """
Cada fork cria mais um processo, e o filho continua do mesmo ponto que o pai. Se ele não sai do laço, também
cria filhos, e o número dobra a cada volta. Parei o programa antes que isso travasse o computador.
""",
    ),
    (
        "kill-de-fora",
        """
Esse número de processo não é do seu programa. Com -1, o kill alcançaria todos os seus programas abertos. Confira
se o fork deu certo antes de guardar o pid. Impedi o sinal de sair.
""",
    ),
    ("nulo", NULO),
    (
        "posicao",
        """
Essa posição não existe. As posições começam em 0, então a última é o tamanho menos 1. Em um programa
comum, isso poderia passar despercebido e ler ou estragar outra variável.
""",
    ),
    (
        "conta-grande",
        """
O resultado passou do limite do tipo: um int vai até cerca de 2 bilhões. Conforme o caso, confira antes de
fazer a conta, mude a conta para ela nunca passar do limite, ou use outro tipo: um maior, ou um unsigned,
que pode dar a volta.
""",
    ),
    (
        "deslocamento",
        """
O << e o >> só aceitam de 0 até o número de bits do tipo menos 1. Em um int são 32 bits, e o último é o
do sinal: para usar todos, prefira unsigned.
""",
    ),
    (
        "valor-invalido",
        """
Essa variável guarda lixo, porque nunca recebeu um valor. O C não começa em zero sozinho, nem nos
campos de um struct nem na memória do malloc.
""",
    ),
    (
        "tamanho-invalido",
        """
O tamanho de um array precisa ser maior que zero. Confira a variável que está entre os colchetes.
""",
    ),
    (
        "indefinido",
        """
O programa fez algo para o qual o C não define um resultado. Em um programa comum, isso poderia passar
despercebido e dar um valor absurdo.
""",
    ),
    (
        "divisao-por-zero",
        """
Não dá para dividir um número inteiro por zero, nem com / nem com %.
""",
    ),
    (
        "pilha",
        """
Uma função ficou chamando a si mesma até acabar o espaço reservado para as chamadas, a pilha. Confira
o caso que deveria parar.
""",
    ),
    (
        "fora-do-bloco",
        """
O programa saiu da memória que pediu com malloc. O tamanho pedido é em bytes, então multiplique a
quantidade por sizeof. A última posição é a quantidade menos 1. Em um texto, conte também o '\\0'.
""",
    ),
    ("depois-do-free", MEMORIA_DEVOLVIDA),
    (
        "free-duplo",
        """
Cada malloc pede um free, e um só. Essa memória já tinha sido devolvida.
""",
    ),
    ("free-invalido", SO_O_QUE_VEIO_DE_MALLOC),
    (
        "vazamento",
        """
O programa pediu memória e terminou sem devolvê-la. Cada malloc, calloc ou strdup precisa de um free.
""",
    ),
    (
        "arquivo-aberto",
        """
O programa abriu um arquivo e terminou sem fechá-lo. Cada fopen precisa de um fclose.
""",
    ),
    (
        "fclose-duplo",
        """
Cada fopen pede um fclose, e um só. Esse arquivo já tinha sido fechado.
""",
    ),
    (
        "so-leitura",
        """
Um texto entre aspas duplas fica em uma parte do programa que não pode ser mudada. Para poder mudar,
guarde-o em um array: char nome[] = "Ana";
""",
    ),
    (
        "estouro",
        """
O programa escreveu além do fim de um array, por cima de outras variáveis. Se foi um texto, falta
espaço, e o '\\0' do fim também conta.
""",
    ),
    (
        "assert",
        """
O assert confere algo que o programa supõe ser verdade e o derruba quando não é. A condição dele está
na mensagem.
""",
    ),
    (
        "endereco-invalido",
        """
O programa usou um endereço que não é dele. Costuma ser um ponteiro sem valor inicial, como um campo de
struct que ninguém preencheu, ou que aponta para algo que já sumiu.
""",
    ),
    (
        "abortado",
        """
O programa desistiu no meio, porque algo que nunca deveria acontecer aconteceu.
""",
    ),
    (
        "sinal",
        """
O sistema encerrou o programa à força, e ele não teve tempo de dizer por quê.
""",
    ),
]
