// Exercício 35: Uma macro que são duas linhas
//
// ZERAR faz duas coisas. Dentro de um if sem chaves, só a primeira fica no if, e
// o else perde o par. O truque que resolve isso está em toda biblioteca de C.

#include "teste.h"

#define ZERAR(a, b) a = 0; b = 0 // TODO: as duas precisam valer por um comando só

static int placar(bool recomecar, int casa, int fora) {
    if (recomecar)
        ZERAR(casa, fora);
    else
        casa += 1;
    return casa * 10 + fora;
}

int main(void) {
    igual(placar(false, 2, 1), 31);
    igual(placar(true, 2, 1), 0);
}
