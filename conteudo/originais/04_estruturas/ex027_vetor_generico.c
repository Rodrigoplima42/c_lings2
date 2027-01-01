// Exercício 27: Um vetor para qualquer tipo
//
// Este vetor não sabe o tipo dos itens, só o tamanho de cada um em bytes. Para
// achar o item i, é preciso andar i vezes esse tamanho. lugar anda de byte em
// byte.

#include "teste.h"

typedef struct {
    char *dados;
    size_t tamanho_item, quantos;
} Vetor;

static void *lugar(const Vetor *v, size_t i) {
    return v->dados + i; // TODO: cada item ocupa vários bytes
}

static void guardar(Vetor *v, size_t i, const void *item) {
    memcpy(lugar(v, i), item, v->tamanho_item);
}

int main(void) {
    Vetor pesos = {malloc(3 * sizeof(double)), sizeof(double), 3};
    for (size_t i = 0; i < 3; i++) guardar(&pesos, i, &(double){i + 0.5});

    double lido[3];
    for (size_t i = 0; i < 3; i++) memcpy(&lido[i], lugar(&pesos, i), sizeof(double));
    igual(lido[0], 0.5);
    igual(lido[1], 1.5);
    igual(lido[2], 2.5);
    free(pesos.dados);
}
