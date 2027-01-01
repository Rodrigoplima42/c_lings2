// Exercício 15: Abrir espaço no meio
//
// inserir empurra os itens uma casa para a direita e põe o novo no lugar. O
// trecho de onde se copia e o trecho para onde se copia têm itens em comum, e o
// memcpy não aceita isso.

#include "teste.h"

/** O array precisa ter espaço para mais um. */
static void inserir(int *itens, int quantos, int posicao, int novo) {
    size_t bytes = (quantos - posicao) * sizeof(int);
    memcpy(&itens[posicao + 1], &itens[posicao], bytes); // TODO: troque por quem aceita isso
    itens[posicao] = novo;
}

int main(void) {
    int fila[6] = {10, 20, 40, 50, 60};
    inserir(fila, 5, 2, 30);
    igual(fila[1], 20);
    igual(fila[2], 30);
    igual(fila[3], 40);
    igual(fila[5], 60);
}
