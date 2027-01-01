// Exercício 11: Olhar os bits de um float
//
// bits devolve os 32 bits de um float como um número inteiro. Ela lê o endereço
// do float como se lá houvesse um inteiro. O C proíbe ler um valor por um
// ponteiro de outro tipo, e com -O2 o resultado pode ser lixo.
//
// Opções do gcc: -O2

#include <stdint.h>
#include "teste.h"

static uint32_t bits(float numero) {
    uint32_t copia;
    memcpy(&copia, &numero, sizeof copia);
    return copia;
}

int main(void) {
    igual(bits(0.0f), 0);
    igual(bits(1.0f), 0x3F800000);
    igual(bits(-2.0f), 0xC0000000);
}
