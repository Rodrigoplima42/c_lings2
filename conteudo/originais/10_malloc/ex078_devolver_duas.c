// Exercício 78: Peça 10: pegar o free repetido
//
// Devolver duas vezes o mesmo bloco estraga tudo em silêncio. O seu malloc pode
// perceber: a etiqueta diz se o bloco já está livre. devolver precisa avisar que
// recusou.

#include "teste.h"

#define SELO 0xC0FFEE

typedef struct {
    size_t tamanho;
    int selo; // só um cabeçalho de verdade tem este número
    bool livre;
} Bloco;

static _Alignas(16) char area[256];
static size_t usado = 0;

static void *pedir(size_t tamanho) {
    Bloco *b = (Bloco *)(area + usado);
    *b = (Bloco){.tamanho = (tamanho + 15) / 16 * 16, .selo = SELO};
    usado += sizeof(Bloco) + b->tamanho;
    return b + 1;
}

/** Devolve false se o endereço não puder ser devolvido. */
static bool devolver(void *dados) {
    Bloco *b = (Bloco *)dados - 1;
    if (b->selo != SELO) return false; // não veio do pedir
    // TODO: recuse também o que já foi devolvido
    b->livre = true;
    return true;
}

int main(void) {
    char *a = pedir(32);
    memset(a, 0, 32);
    igual(devolver(a + 16), false);
    igual(devolver(a), true);
    igual(devolver(a), false);
}
