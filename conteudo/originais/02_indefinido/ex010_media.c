// Exercício 10: O meio de dois números
//
// Uma busca binária precisa do meio entre duas posições. Somar e dividir por 2
// parece óbvio, e ficou anos escondido em bibliotecas famosas como um defeito:
// com posições grandes, a soma não cabe.

#include <limits.h>
#include "teste.h"

static int meio(int inicio, int fim) {
    return (inicio + fim) / 2; // TODO: chegue ao meio sem passar do fim
}

int main(void) {
    igual(meio(0, 10), 5);
    igual(meio(10, 20), 15);
    igual(meio(2000000000, 2100000000), 2050000000);
    igual(meio(INT_MAX - 2, INT_MAX), INT_MAX - 1);
}
