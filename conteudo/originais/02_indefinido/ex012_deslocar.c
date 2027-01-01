// Exercício 12: O bit 40 de um número
//
// Uma permissão por bit cabe em um inteiro de 64 bits. ligar acende o bit
// pedido. Com os bits baixos funciona. Com o 40, o 1 que será deslocado não tem
// 40 bits para andar.

#include <stdint.h>
#include "teste.h"

static uint64_t ligar(uint64_t permissoes, int bit) {
    return permissoes | (1 << bit); // TODO: este 1 é um int, de 32 bits
}

int main(void) {
    igual(ligar(0, 0), 1);
    igual(ligar(1, 3), 9);
    igual(ligar(0, 40), 1099511627776);
    igual(ligar(0, 62), 4611686018427387904);
}
