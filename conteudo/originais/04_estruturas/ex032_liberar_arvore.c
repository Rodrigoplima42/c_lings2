// Exercício 32: Derrubar a árvore na ordem certa
//
// liberar percorre a árvore inteira e devolve cada nó. Só que ela devolve o nó e
// depois pergunta a ele onde estão os filhos.

#include "teste.h"

typedef struct No {
    int valor;
    struct No *esquerda, *direita;
} No;

static No *criar(int valor, No *esquerda, No *direita) {
    No *novo = malloc(sizeof *novo);
    *novo = (No){valor, esquerda, direita};
    return novo;
}

static int liberados = 0;

static void liberar(No *no) {
    if (no == NULL) return;
    free(no); // TODO: o nó ainda é necessário nas duas linhas de baixo
    liberar(no->esquerda);
    liberar(no->direita);
    liberados++;
}

int main(void) {
    No *raiz = criar(50, criar(30, NULL, criar(40, NULL, NULL)), criar(70, NULL, NULL));
    liberar(raiz);
    igual(liberados, 4);
}
