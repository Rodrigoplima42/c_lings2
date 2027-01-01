// Exercício 26: Crescer dobrando
//
// Um vetor que cresce começa sem nenhum espaço e, quando enche, dobra de
// tamanho. Só que o dobro de zero é zero, e ele nunca sai do lugar.

#include "teste.h"

typedef struct {
    int *itens;
    size_t quantos, cabem;
} Vetor;

static void empurrar(Vetor *v, int item) {
    if (v->quantos == v->cabem) {
        v->cabem = v->cabem * 2; // TODO: e na primeira vez?
        v->itens = realloc(v->itens, v->cabem * sizeof *v->itens);
        if (v->itens == NULL) exit(1);
    }
    v->itens[v->quantos++] = item;
}

int main(void) {
    Vetor v = {0};
    for (int i = 0; i < 100; i++) empurrar(&v, i * i);
    igual(v.quantos, 100);
    igual(v.itens[0], 0);
    igual(v.itens[99], 9801);
    igual(v.cabem, 128);
    free(v.itens);
}
