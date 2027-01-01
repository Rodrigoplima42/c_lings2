// Exercício 14: Duas mudanças na mesma conta
//
// numerar preenche um array com 0, 1, 2 e assim por diante. Para economizar uma
// linha, alguém usou i e mudou i na mesma expressão. O C não diz qual acontece
// primeiro.

#include "teste.h"

static void numerar(int *numeros, int quantos) {
    int i = 0;
    while (i < quantos) {
        numeros[i] = i++; // TODO: separe o uso e a mudança
    }
}

int main(void) {
    int numeros[4] = {9, 9, 9, 9};
    numerar(numeros, 4);
    igual(numeros[0], 0);
    igual(numeros[1], 1);
    igual(numeros[3], 3);
}
