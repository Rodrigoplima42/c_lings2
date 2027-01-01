// Exercício 80: Peça 12: um programa com o seu malloc
//
// Aqui estão todas as peças juntas. Um programa de verdade, que conta palavras, só usa
// o seu malloc. Faltam dois consertos: cortar os blocos grandes em pedir, e juntar com
// os dois vizinhos em devolver. No fim, toda a memória tem que voltar a ser um bloco
// só.

#include <ctype.h>
#include <sys/mman.h>
#include "teste.h"

#define AREA (64 * 1024)

typedef struct Bloco {
    size_t tamanho;
    struct Bloco *anterior, *proximo;
    size_t livre;
} Bloco;

static Bloco *primeiro = NULL;
static int areas = 0;

static bool encostam(const Bloco *a, const Bloco *b) {
    return a != NULL && b != NULL && (const char *)(a + 1) + a->tamanho == (const char *)b;
}

static void ligar(Bloco *a, Bloco *b) {
    if (a != NULL) a->proximo = b;
    if (b != NULL) b->anterior = a;
}

static void dividir(Bloco *b, size_t tamanho) {
    if (b->tamanho < tamanho + sizeof(Bloco) + 16) return;
    Bloco *resto = (Bloco *)((char *)(b + 1) + tamanho);
    *resto = (Bloco){.tamanho = b->tamanho - tamanho - sizeof(Bloco), .livre = true};
    ligar(resto, b->proximo);
    ligar(b, resto);
    b->tamanho = tamanho;
}

static void juntar(Bloco *b) {
    if (!encostam(b, b->proximo) || !b->livre || !b->proximo->livre) return;
    b->tamanho += sizeof(Bloco) + b->proximo->tamanho;
    ligar(b, b->proximo->proximo);
}

static Bloco *nova_area(void) {
    Bloco *b = mmap(NULL, AREA, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (b == MAP_FAILED) return NULL;
    *b = (Bloco){.tamanho = AREA - sizeof(Bloco), .livre = true};
    ligar(b, primeiro);
    primeiro = b;
    areas++;
    return b;
}

static void *pedir(size_t tamanho) {
    if (tamanho > AREA - sizeof(Bloco)) return NULL;
    tamanho = (tamanho + 15) / 16 * 16;
    Bloco *b = primeiro;
    while (b != NULL && !(b->livre && b->tamanho >= tamanho)) b = b->proximo;
    if (b == NULL) b = nova_area();
    if (b == NULL) return NULL;
    // TODO: fique só com o necessário
    b->livre = false;
    return b + 1;
}

static void devolver(void *dados) {
    if (dados == NULL) return;
    Bloco *b = (Bloco *)dados - 1;
    b->livre = true;
    // TODO: junte com o vizinho da direita e com o da esquerda
}

// Daqui para baixo é o programa. Ele não sabe de onde vem a memória.

typedef struct Palavra {
    struct Palavra *proxima;
    int vezes;
    char texto[];
} Palavra;

static Palavra *baldes[16];

static Palavra *achar(const char *texto, size_t n) {
    unsigned h = 5381;
    for (size_t i = 0; i < n; i++) h = h * 33 + (unsigned char)texto[i];
    Palavra **balde = &baldes[h % 16];
    for (Palavra *p = *balde; p != NULL; p = p->proxima) {
        if (strncmp(p->texto, texto, n) == 0 && p->texto[n] == '\0') return p;
    }
    Palavra *nova = pedir(sizeof *nova + n + 1);
    if (nova == NULL) exit(1);
    nova->vezes = 0;
    nova->proxima = *balde;
    memcpy(nova->texto, texto, n);
    nova->texto[n] = '\0';
    return *balde = nova;
}

static void contar(const char *texto) {
    while (*texto != '\0') {
        size_t n = 0;
        while (isalpha((unsigned char)texto[n])) n++;
        if (n > 0) achar(texto, n)->vezes++;
        texto += n > 0 ? n : 1;
    }
}

static void esquecer(void) {
    for (int i = 0; i < 16; i++) {
        while (baldes[i] != NULL) {
            Palavra *p = baldes[i];
            baldes[i] = p->proxima;
            devolver(p);
        }
    }
}

int main(void) {
    contar("o rato roeu a roupa do rei de roma e a rainha roeu o resto do rato");
    igual(achar("rato", 4)->vezes, 2);
    igual(achar("roeu", 4)->vezes, 2);
    igual(achar("rei", 3)->vezes, 1);
    igual(areas, 1);

    esquecer();
    igual(primeiro->proximo == NULL, true);
    igual(primeiro->tamanho, AREA - sizeof(Bloco));
}
