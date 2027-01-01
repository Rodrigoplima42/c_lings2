// Exercício 76: Peça 8: calloc, e a conta que dá a volta
//
// pedir_zerado recebe a quantidade e o tamanho de cada item. Se a multiplicação não
// couber, ela dá a volta e vira um número pequeno: o bloco sai muito menor do que o
// pedido. É preciso recusar.

#include <stdint.h>
#include "teste.h"

static _Alignas(16) char area[256];
static size_t usado = 0;

static void *pedir(size_t tamanho) { // só o necessário para este exercício
    if (tamanho > sizeof area - usado) return NULL;
    void *dados = area + usado;
    usado += tamanho;
    return dados;
}

static void *pedir_zerado(size_t quantos, size_t cada) {
    // TODO: recuse se quantos * cada não couber em um size_t
    size_t total = quantos * cada;
    void *dados = pedir(total);
    if (dados != NULL) memset(dados, 0, total);
    return dados;
}

int main(void) {
    memset(area, 'x', sizeof area);
    int *notas = pedir_zerado(4, sizeof *notas);
    igual(notas[0], 0);
    igual(notas[3], 0);
    igual(area[16], 'x');

    igual(pedir_zerado(SIZE_MAX / 2 + 1, 2), NULL);
    igual(pedir_zerado(SIZE_MAX / 4 + 2, 4), NULL);
    igual(usado, 16);
}
