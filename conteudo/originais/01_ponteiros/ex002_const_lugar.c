// Exercício 2: De que lado do asterisco
//
// somar anda com um ponteiro pelo array. O const está lá, mas do lado errado do
// asterisco: prende o ponteiro, que precisa andar, e solta os números, que não
// deveriam mudar.

#include "teste.h"

static int somar(const int *numeros, int quantos) {
    const int *fim = numeros + quantos;
    int total = 0;
    for (const int *const p = numeros; p < fim; p++) { // TODO: solte o ponteiro
        total += *p;
    }
    return total;
}

int main(void) {
    const int vendas[] = {10, 20, 30, 40};
    igual(somar(vendas, 4), 100);
    igual(somar(vendas, 0), 0);
}
