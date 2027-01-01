// Exercício 31: Para que lado descer
//
// Em uma árvore de busca, os menores ficam à esquerda e os maiores, à direita.
// inserir desce até achar uma seta vazia. Há um engano na hora de escolher o
// lado.

#include "teste.h"

typedef struct No {
    int valor;
    struct No *esquerda, *direita;
} No;

static void inserir(No **seta, No *novo) {
    while (*seta != NULL) {
        seta = novo->valor < (*seta)->valor ? &(*seta)->esquerda : &(*seta)->direita;
    }
    *seta = novo;
}

static int altura(const No *no) {
    if (no == NULL) return 0;
    int e = altura(no->esquerda), d = altura(no->direita);
    return 1 + (e > d ? e : d);
}

int main(void) {
    No nos[] = {{50}, {30}, {70}, {20}, {40}, {60}, {80}};
    No *raiz = NULL;
    for (int i = 0; i < 7; i++) inserir(&raiz, &nos[i]);
    igual(raiz->valor, 50);
    igual(raiz->esquerda != NULL, true);
    igual(raiz->esquerda->valor, 30);
    igual(raiz->direita->esquerda->valor, 60);
    igual(altura(raiz), 3);
}
