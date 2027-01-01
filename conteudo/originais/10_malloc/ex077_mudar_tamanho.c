// Exercício 77: Peça 9: realloc
//
// mudar leva os dados para um bloco de outro tamanho. Ao diminuir, ela copia mais do
// que cabe no bloco novo, e passa por cima do vizinho.

#include "teste.h"

typedef struct {
    size_t tamanho;
    size_t reserva;
} Bloco;

static _Alignas(16) char area[1024];
static size_t usado = 0;

static void *pedir(size_t tamanho) {
    tamanho = (tamanho + 15) / 16 * 16;
    Bloco *b = (Bloco *)(area + usado);
    b->tamanho = tamanho;
    usado += sizeof(Bloco) + tamanho;
    return b + 1;
}

static void *mudar(void *dados, size_t tamanho) {
    if (dados == NULL) return pedir(tamanho);
    size_t antigo = ((Bloco *)dados - 1)->tamanho;
    void *novo = pedir(tamanho);
    size_t copiar = antigo; // TODO: o menor entre o antigo e o novo
    memcpy(novo, dados, copiar);
    return novo;
}

int main(void) {
    char *texto = mudar(NULL, 16);
    strcpy(texto, "abcdefghijklmno");
    texto = mudar(texto, 64);
    igual(texto, "abcdefghijklmno");

    memset(area + usado, '-', 100);
    texto = mudar(texto, 4);
    igual(strncmp(texto, "abcd", 4), 0);
    igual(texto[4], '-');
    igual(((Bloco *)texto - 1)->tamanho, 16);
}
