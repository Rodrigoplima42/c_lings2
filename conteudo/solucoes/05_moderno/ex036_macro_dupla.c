// Exercício 36: O argumento que roda duas vezes
//
// MAIOR devolve o maior de dois valores. Como ela copia o texto do argumento para
// dois lugares, uma chamada de função lá dentro acontece duas vezes.

#include "teste.h"

#define MAIOR(a, b) ({ typeof(a) x_ = (a); typeof(b) y_ = (b); x_ > y_ ? x_ : y_; })

static int sorteios = 0;

static int sortear(void) { return ++sorteios * 10; }

int main(void) {
    igual(MAIOR(3, 8), 8);
    igual(MAIOR(2.5, 1.5), 2.5);

    int maior = MAIOR(sortear(), 5);
    igual(maior, 10);
    igual(sorteios, 1);
}
