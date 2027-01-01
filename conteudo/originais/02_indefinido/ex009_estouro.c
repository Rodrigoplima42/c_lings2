// Exercício 9: Conferir antes, e não depois
//
// somar_segura devolve false se a soma não couber em um int. Ela faz a soma e
// depois olha se deu errado. Só que, em C, um int que estoura não tem
// resultado definido: quando ela olha, já é tarde.

#include <limits.h>
#include "teste.h"

static bool somar_segura(int a, int b, int *resultado) { // a e b são positivos
    if (a + b < 0) return false; // TODO: confira sem fazer a soma
    *resultado = a + b;
    return true;
}

int main(void) {
    int soma = 0;
    igual(somar_segura(2, 3, &soma), true);
    igual(soma, 5);
    igual(somar_segura(INT_MAX, 1, &soma), false);
    igual(soma, 5);
}
