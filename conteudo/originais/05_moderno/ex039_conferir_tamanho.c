// Exercício 39: Um erro antes de rodar
//
// O cabeçalho de um arquivo tem 6 bytes, sem buracos: 2 da marca e 4 do tamanho.
// Um _Static_assert confere isso ao compilar, e avisou que o struct não está
// assim.

#include <stdint.h>
#include "teste.h"

typedef struct { // TODO: peça ao gcc para não deixar buracos
    uint16_t marca;
    uint32_t tamanho;
} Cabecalho;

_Static_assert(sizeof(Cabecalho) == 6, "o cabecalho precisa ter 6 bytes");

int main(void) {
    const unsigned char arquivo[] = {0x42, 0x4D, 0x0A, 0x00, 0x00, 0x00};
    Cabecalho c;
    memcpy(&c, arquivo, sizeof c);
    igual(c.marca, 0x4D42);
    igual(c.tamanho, 10);
}
