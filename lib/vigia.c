// Ligado a todo exercício. Em C, usar memória errada quase nunca dá uma mensagem útil, e às vezes
// parece até funcionar. O vigia fica no lugar do malloc, do free e companhia (com o -Wl,--wrap do
// ligador), faz esses erros derrubarem o programa sempre e conta ao c_lings2 o que aconteceu e onde.
//
// Cada malloc recebe páginas de memória só dele, encostado no fim delas, com uma página proibida em
// seguida. O free proíbe as páginas em vez de reaproveitá-las. É caro demais para um programa de
// verdade, mas não exige instalar nada, ao contrário do -fsanitize=address.
//
// Também impede que um fork em laço ou um kill errado alcance o resto do computador.

#define _GNU_SOURCE
#include <errno.h>
#include <execinfo.h>
#include <pthread.h>
#include <signal.h>
#include <stdatomic.h>
#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <sys/resource.h>
#include <ucontext.h>
#include <unistd.h>

#define SAIDA_DE_QUEDA 99
#define MAX_QUADROS 32
#define MAX_BLOCOS 30000
#define MAX_ARQUIVOS 64
#define MAX_FILHOS 40
#define LIMITE_MEMORIA ((size_t)256 << 20)
#define ENDERECO_INVALIDO "acesso a um endereço de memória inválido"

typedef struct {
    char *base;
    size_t mapeado;  // sem contar a página proibida
    char *inicio;
    size_t tamanho;
    bool vivo;
    int total_quadros;
    void *quadros[MAX_QUADROS];
} Bloco;

typedef struct {
    FILE *arquivo;
    int total_quadros;
    void *quadros[MAX_QUADROS];
} Aberto;

static Bloco blocos[MAX_BLOCOS];
static int total_blocos = 0;
static size_t em_uso = 0;
static Aberto abertos[MAX_ARQUIVOS];
static char *topo_da_pilha = NULL;
static pthread_mutex_t trava = PTHREAD_MUTEX_INITIALIZER;  // as threads usam o malloc ao mesmo tempo
static atomic_int *filhos = NULL;                          // dividido com todos os processos do exercício
static bool sou_filho = false;

FILE *__real_fopen(const char *caminho, const char *modo);
int __real_fclose(FILE *arquivo);
void *__real_memcpy(void *destino, const void *origem, size_t tamanho);
pid_t __real_fork(void);
int __real_kill(pid_t pid, int sinal);

/** Avisa o c_lings2 (veja _ler_queda em executor.py) e encerra. O \x01 separa o aviso da saída. */
static _Noreturn void cair_em(const char *codigo, const char *detalhe, void *const *quadros, int total) {
    char aviso[4096];
    fflush(stdout);
    int n = snprintf(aviso, sizeof aviso, "\n\x01%s\n%.500s\n", codigo, detalhe);
    for (int i = 0; i < total; i++) n += snprintf(aviso + n, sizeof aviso - n, "%p ", quadros[i]);
    aviso[n++] = '\n';  // quem caiu pode ser um filho, e o pai ainda vai escrever
    if (write(STDOUT_FILENO, aviso, n) < 0) _exit(SAIDA_DE_QUEDA + 1);
    _exit(SAIDA_DE_QUEDA);
}

static _Noreturn void cair(const char *codigo, const char *detalhe) {
    void *quadros[MAX_QUADROS];
    cair_em(codigo, detalhe, quadros, backtrace(quadros, MAX_QUADROS));
}

/** Os quadros são de quem chamou malloc, calloc, realloc ou strdup. */
static void *alocar(size_t tamanho) {
    if (total_blocos == MAX_BLOCOS || tamanho > LIMITE_MEMORIA - em_uso) {
        errno = ENOMEM;
        return NULL;
    }

    const size_t pagina = getpagesize();
    size_t mapeado = (tamanho + pagina - 1) / pagina * pagina;
    if (mapeado == 0) mapeado = pagina;
    char *mapa = mmap(NULL, mapeado + pagina, PROT_NONE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (mapa == MAP_FAILED || mprotect(mapa, mapeado, PROT_READ | PROT_WRITE) != 0) return NULL;

    Bloco *b = &blocos[total_blocos++];
    b->base = mapa;
    b->mapeado = mapeado;
    b->inicio = mapa + mapeado - tamanho;
    b->tamanho = tamanho;
    b->vivo = true;
    b->total_quadros = backtrace(b->quadros, MAX_QUADROS);
    em_uso += tamanho;
    memset(b->inicio, 0xBE, tamanho);  // lixo visível, para um valor esquecido não parecer zero
    return b->inicio;
}

/** O bloco que começa nesse endereço; se não for possível liberá-lo, encerra o programa. */
static Bloco *achar_vivo(void *ponteiro) {
    int i = total_blocos - 1;
    while (i >= 0 && blocos[i].inicio != ponteiro) i--;
    if (i < 0) cair("free-invalido", "free em um endereço que não veio de um malloc");
    if (!blocos[i].vivo) cair("free-duplo", "free pela segunda vez no mesmo endereço");
    return &blocos[i];
}

static void liberar(Bloco *b) {
    b->vivo = false;
    em_uso -= b->tamanho;
    madvise(b->base, b->mapeado, MADV_DONTNEED);
    mprotect(b->base, b->mapeado, PROT_NONE);
}

static void *alocar_travado(size_t tamanho) {
    pthread_mutex_lock(&trava);
    void *novo = alocar(tamanho);
    pthread_mutex_unlock(&trava);
    return novo;
}

void *__wrap_malloc(size_t tamanho) { return alocar_travado(tamanho); }

void __wrap_free(void *ponteiro) {
    if (ponteiro == NULL) return;
    pthread_mutex_lock(&trava);
    liberar(achar_vivo(ponteiro));
    pthread_mutex_unlock(&trava);
}

void *__wrap_calloc(size_t quantidade, size_t tamanho) {
    size_t total;
    if (__builtin_mul_overflow(quantidade, tamanho, &total)) return NULL;
    void *novo = alocar_travado(total);
    if (novo != NULL) memset(novo, 0, total);
    return novo;
}

/** Muda sempre de lugar, para um ponteiro antigo que ficou para trás nunca funcionar por sorte. */
void *__wrap_realloc(void *ponteiro, size_t tamanho) {
    if (ponteiro == NULL) return alocar_travado(tamanho);
    pthread_mutex_lock(&trava);
    Bloco *antigo = achar_vivo(ponteiro);
    void *novo = alocar(tamanho);
    if (novo != NULL) {
        __real_memcpy(novo, ponteiro, antigo->tamanho < tamanho ? antigo->tamanho : tamanho);
        liberar(antigo);
    }
    pthread_mutex_unlock(&trava);
    return novo;
}

// Estas pedem memória por dentro da libc, onde o --wrap não alcança.

char *__wrap_strndup(const char *texto, size_t maximo) {
    size_t tamanho = strnlen(texto, maximo);
    char *novo = alocar_travado(tamanho + 1);
    if (novo == NULL) return NULL;
    __real_memcpy(novo, texto, tamanho);
    novo[tamanho] = '\0';
    return novo;
}

char *__wrap_strdup(const char *texto) { return __wrap_strndup(texto, SIZE_MAX); }

ssize_t __wrap_getline(char **linha, size_t *capacidade, FILE *arquivo) {
    size_t n = 0;
    if (*linha == NULL) *capacidade = 0;
    for (int c; (c = fgetc(arquivo)) != EOF;) {
        if (n + 2 > *capacidade) {
            size_t nova = *capacidade < 64 ? 128 : *capacidade * 2;
            char *maior = __wrap_realloc(*linha, nova);
            if (maior == NULL) return -1;
            *linha = maior;
            *capacidade = nova;
        }
        (*linha)[n++] = (char)c;
        (*linha)[n] = '\0';
        if (c == '\n') break;
    }
    return n > 0 ? (ssize_t)n : -1;
}

static void conferir_copia(const char *destino, const char *origem, size_t tamanho) {
    if (destino < origem + tamanho && origem < destino + tamanho) {
        cair("sobreposicao", "memcpy entre dois trechos que se sobrepõem");
    }
}

void *__wrap_memcpy(void *destino, const void *origem, size_t tamanho) {
    conferir_copia(destino, origem, tamanho);
    return __real_memcpy(destino, origem, tamanho);
}

void *__wrap___memcpy_chk(void *destino, const void *origem, size_t tamanho, size_t cabe) {
    if (tamanho > cabe) cair("estouro", "algo foi escrito além do fim de um array");
    return __wrap_memcpy(destino, origem, tamanho);
}

/** Cada exercício usa poucos filhos. Muitos são sinal de um fork em laço, que travaria o computador. */
pid_t __wrap_fork(void) {
    if (atomic_fetch_add(filhos, 1) >= MAX_FILHOS) cair("filhos-demais", "o programa criou processos demais");
    pid_t pid = __real_fork();
    if (pid == 0) sou_filho = true;
    return pid;
}

/** O kill aceita -1, que quer dizer "todos os processos deste usuário". Aqui, só vale para os do exercício. */
int __wrap_kill(pid_t pid, int sinal) {
    if (pid < 0 || (pid > 0 && getsid(pid) != getsid(0))) {
        cair("kill-de-fora", "kill em um processo que não é deste programa");
    }
    return __real_kill(pid, sinal);
}

FILE *__wrap_fopen(const char *caminho, const char *modo) {
    FILE *arquivo = __real_fopen(caminho, modo);
    for (int i = 0; arquivo != NULL && i < MAX_ARQUIVOS; i++) {
        if (abertos[i].arquivo != NULL) continue;
        abertos[i].arquivo = arquivo;
        abertos[i].total_quadros = backtrace(abertos[i].quadros, MAX_QUADROS);
        break;
    }
    return arquivo;
}

int __wrap_fclose(FILE *arquivo) {
    if (arquivo == NULL) cair("nulo", "acesso por um ponteiro nulo");
    bool achou = arquivo == stdin || arquivo == stdout || arquivo == stderr;
    for (int i = 0; !achou && i < MAX_ARQUIVOS; i++) {
        if (abertos[i].arquivo != arquivo) continue;
        abertos[i].arquivo = NULL;
        achou = true;
    }
    if (!achou) cair("fclose-duplo", "fclose em um arquivo que não está aberto");
    return __real_fclose(arquivo);
}

/** Encerra o programa se o endereço for de um bloco, ou da página proibida logo depois dele. */
static void conferir_bloco(const char *endereco, void *const *quadros, int total) {
    for (int i = 0; i < total_blocos; i++) {
        const Bloco *b = &blocos[i];
        if (endereco < b->base || endereco >= b->base + b->mapeado + getpagesize()) continue;
        if (b->vivo) cair_em("fora-do-bloco", "acesso fora da memória pedida com malloc", quadros, total);
        cair_em("depois-do-free", "uso de memória que já foi devolvida", quadros, total);
    }
}

static bool na_pilha(const char *endereco) {
    struct rlimit limite;
    getrlimit(RLIMIT_STACK, &limite);
    size_t tamanho = limite.rlim_cur == RLIM_INFINITY ? (size_t)8 << 20 : limite.rlim_cur;
    return endereco < topo_da_pilha && endereco > topo_da_pilha - tamanho - ((size_t)1 << 20);
}

static void *instrucao_atual(void *contexto) {
#if defined(__x86_64__)
    return (void *)((ucontext_t *)contexto)->uc_mcontext.gregs[REG_RIP];
#elif defined(__aarch64__)
    return (void *)((ucontext_t *)contexto)->uc_mcontext.pc;
#else
    (void)contexto;
    return NULL;
#endif
}

static void ao_receber_sinal(int sinal, siginfo_t *info, void *contexto) {
    void *quadros[MAX_QUADROS];
    int total = backtrace(quadros, MAX_QUADROS);
    // Os outros quadros são endereços de retorno, um passo à frente da chamada, e o c_lings2 desconta
    // esse passo. O da instrução que falhou é exato, então soma o passo aqui.
    void *falhou = instrucao_atual(contexto);
    for (int i = 0; i < total; i++) {
        if (quadros[i] == falhou) quadros[i] = (char *)quadros[i] + 1;
    }

    if (sinal == SIGABRT) cair_em("abortado", "o programa foi abortado", quadros, total);
    if (sinal == SIGFPE) cair_em("divisao-por-zero", "divisão inteira por zero", quadros, total);
    if (sinal == SIGILL || sinal == SIGTRAP) cair_em("indefinido", "comportamento indefinido", quadros, total);

    // Um endereço que nem poderia existir, como o lixo de um ponteiro sem valor, chega aqui como 0.
    if (info->si_code == SI_KERNEL) cair_em("endereco-invalido", ENDERECO_INVALIDO, quadros, total);
    char *endereco = info->si_addr;
    if ((uintptr_t)endereco < 65536) cair_em("nulo", "acesso por um ponteiro nulo", quadros, total);
    if (na_pilha(endereco)) cair_em("pilha", "as chamadas de função encheram a pilha", quadros, total);
    conferir_bloco(endereco, quadros, total);
    extern const char __executable_start, edata;  // criados pelo ligador
    if (endereco >= &__executable_start && endereco < &edata) {
        cair_em("so-leitura", "tentativa de mudar um texto fixo do programa", quadros, total);
    }
    cair_em("endereco-invalido", ENDERECO_INVALIDO, quadros, total);
}

// O -fsanitize=undefined põe no programa chamadas a estas funções, para quando algo não tem um
// resultado definido em C. Normalmente elas vêm da biblioteca libubsan, que nem sempre está instalada.
// Os nomes, os parâmetros e as estruturas são os que o gcc usa.

typedef struct {
    const char *arquivo;
    uint32_t linha, coluna;
} Lugar;

typedef struct {
    uint16_t especie;  // 0 para um inteiro
    uint16_t detalhe;  // em um inteiro: o último bit diz se tem sinal, e os outros, o tamanho
    char nome[];       // já entre aspas simples
} Tipo;

typedef struct {
    Lugar lugar;
    const Tipo *tipo;
    const Tipo *outro;  // só em algumas
} Dados;

typedef struct {
    Lugar lugar;
    const Tipo *tipo;
    uint8_t alinhamento;  // como expoente: 3 quer dizer 8
    uint8_t especie;
} Acesso;

/** Escreve um inteiro que chegou em um registrador, no tamanho do tipo dele. */
static const char *mostrar(const Tipo *tipo, uintptr_t valor, char texto[32]) {
    int bits = 1 << (tipo->detalhe >> 1);
    if (tipo->especie != 0 || bits > 64) return "um valor";
    if (tipo->detalhe & 1) {
        snprintf(texto, 32, "%lld", (long long)((int64_t)(valor << (64 - bits)) >> (64 - bits)));
    } else {
        snprintf(texto, 32, "%llu", (unsigned long long)valor);
    }
    return texto;
}

static _Noreturn void conta_grande(const Dados *d, uintptr_t a, const char *operador, uintptr_t b) {
    char ta[32], tb[32], detalhe[200];
    snprintf(detalhe, sizeof detalhe, "o resultado de %s %s %s não cabe em %.40s", mostrar(d->tipo, a, ta),
             operador, mostrar(d->tipo, b, tb), d->tipo->nome);
    cair("conta-grande", detalhe);
}

void __ubsan_handle_add_overflow_abort(Dados *d, uintptr_t a, uintptr_t b) { conta_grande(d, a, "+", b); }
void __ubsan_handle_sub_overflow_abort(Dados *d, uintptr_t a, uintptr_t b) { conta_grande(d, a, "-", b); }
void __ubsan_handle_mul_overflow_abort(Dados *d, uintptr_t a, uintptr_t b) { conta_grande(d, a, "*", b); }
void __ubsan_handle_divrem_overflow_abort(Dados *d, uintptr_t a, uintptr_t b) { conta_grande(d, a, "/", b); }
void __ubsan_handle_negate_overflow_abort(Dados *d, uintptr_t a) { conta_grande(d, 0, "-", a); }

void __ubsan_handle_out_of_bounds_abort(Dados *d, uintptr_t posicao) {
    char texto[32], detalhe[200];
    snprintf(detalhe, sizeof detalhe, "a posição %s não existe em um array do tipo %.80s",
             mostrar(d->outro, posicao, texto), d->tipo->nome);
    cair("posicao", detalhe);
}

void __ubsan_handle_shift_out_of_bounds_abort(Dados *d, uintptr_t valor, uintptr_t passos) {
    char tv[32], tp[32], detalhe[200];
    snprintf(detalhe, sizeof detalhe, "deslocar %s por %s bits não tem resultado definido em %.40s",
             mostrar(d->tipo, valor, tv), mostrar(d->outro, passos, tp), d->tipo->nome);
    cair("deslocamento", detalhe);
}

void __ubsan_handle_load_invalid_value_abort(Dados *d, uintptr_t valor) {
    char texto[32], detalhe[200];
    snprintf(detalhe, sizeof detalhe, "%s não é um valor de %.40s", mostrar(d->tipo, valor, texto), d->tipo->nome);
    cair("valor-invalido", detalhe);
}

void __ubsan_handle_vla_bound_not_positive_abort(Dados *d, uintptr_t tamanho) {
    char texto[32], detalhe[200];
    snprintf(detalhe, sizeof detalhe, "um array não pode ter %s posições", mostrar(d->tipo, tamanho, texto));
    cair("tamanho-invalido", detalhe);
}

/** Acesso, por um ponteiro, além do fim de algo cujo tamanho o gcc conhece. */
void __ubsan_handle_type_mismatch_v1_abort(Acesso *d, uintptr_t endereco) {
    if (endereco % ((uintptr_t)1 << d->alinhamento) != 0) {
        char detalhe[200];
        snprintf(detalhe, sizeof detalhe, "%.60s precisa de um endereço múltiplo de %d, e este não é", d->tipo->nome,
                 1 << d->alinhamento);
        cair("desalinhado", detalhe);
    }
    void *quadros[MAX_QUADROS];
    int total = backtrace(quadros, MAX_QUADROS);
    conferir_bloco((const char *)endereco, quadros, total);
    cair_em("posicao", "acesso além do fim de uma variável", quadros, total);
}

void __ubsan_handle_pointer_overflow_abort(Dados *d, uintptr_t base, uintptr_t resultado) {
    (void)d, (void)resultado;
    if (base == 0) cair("nulo", "acesso por um ponteiro nulo");
    cair("endereco-invalido", ENDERECO_INVALIDO);
}

void __ubsan_handle_builtin_unreachable(Dados *d) {
    (void)d;
    cair("indefinido", "comportamento indefinido");
}

__attribute__((constructor)) static void preparar(void) {
    char aqui;
    topo_da_pilha = &aqui + 65536;
    filhos = mmap(NULL, sizeof *filhos, PROT_READ | PROT_WRITE, MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (filhos == MAP_FAILED) _exit(SAIDA_DE_QUEDA + 2);
    setvbuf(stdout, NULL, _IONBF, 0);  // para nada do que foi impresso se perder em uma queda

    static char pilha_reserva[65536];  // sem ela, não haveria onde tratar o estouro da pilha comum
    stack_t reserva = {.ss_sp = pilha_reserva, .ss_size = sizeof pilha_reserva};
    sigaltstack(&reserva, NULL);

    struct sigaction acao = {.sa_sigaction = ao_receber_sinal, .sa_flags = SA_SIGINFO | SA_ONSTACK};
    const int sinais[] = {SIGSEGV, SIGBUS, SIGILL, SIGTRAP, SIGFPE, SIGABRT};
    for (size_t i = 0; i < sizeof sinais / sizeof sinais[0]; i++) sigaction(sinais[i], &acao, NULL);

    void *aquecimento[1];
    backtrace(aquecimento, 1);  // a primeira chamada carrega uma biblioteca, e isso não pode ser em um sinal
}

/** Roda depois do main: o que sobrou vivo ninguém mais vai devolver. */
__attribute__((destructor)) static void conferir_vazamentos(void) {
    if (sou_filho) return;  // a memória que veio do pai é ele quem devolve
    int vivos = 0;
    const Bloco *primeiro = NULL;
    for (int i = 0; i < total_blocos; i++) {
        if (!blocos[i].vivo) continue;
        if (primeiro == NULL) primeiro = &blocos[i];
        vivos++;
    }
    if (primeiro != NULL) {
        char detalhe[128];
        snprintf(detalhe, sizeof detalhe, "memória pedida aqui e nunca devolvida (%d sem free)", vivos);
        cair_em("vazamento", detalhe, primeiro->quadros, primeiro->total_quadros);
    }
    for (int i = 0; i < MAX_ARQUIVOS; i++) {
        if (abertos[i].arquivo == NULL) continue;
        cair_em("arquivo-aberto", "arquivo aberto aqui e nunca fechado", abertos[i].quadros, abertos[i].total_quadros);
    }
}
