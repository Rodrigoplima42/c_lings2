// Exercício 5: Trocar dois valores de qualquer tipo
//
// trocar serve para int, double ou struct, porque copia bytes, sem saber o que
// eles são. Por isso quem chama precisa dizer quantos são. Há um engano na conta
// dos bytes.

#include "teste.h"

static void trocar(void *a, void *b, size_t tamanho) {
    unsigned char *pa = a, *pb = b;
    for (size_t i = 0; i < sizeof(int); i++) { // TODO: nem tudo tem o tamanho de um int
        unsigned char guardado = pa[i];
        pa[i] = pb[i];
        pb[i] = guardado;
    }
}

int main(void) {
    int x = 1, y = 2;
    trocar(&x, &y, sizeof x);
    igual(x, 2);
    igual(y, 1);

    double altura = 1.5, peso = 70.25;
    trocar(&altura, &peso, sizeof altura);
    igual(altura, 70.25);
    igual(peso, 1.5);
}
