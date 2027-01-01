// Exercício 16: O teste que chega tarde
//
// tamanho deveria devolver 0 para uma lista que não existe. A conferência está
// lá, só que uma linha abaixo de onde já era necessária.

#include "teste.h"

typedef struct {
    int quantos;
    int reservados;
} Lista;

static int livres(const Lista *lista) {
    int quantos = lista->quantos;
    if (lista == NULL) return 0; // TODO: a conferência precisa vir antes do uso
    return lista->reservados - quantos;
}

int main(void) {
    Lista compras = {.quantos = 3, .reservados = 8};
    igual(livres(&compras), 5);
    igual(livres(NULL), 0);
}
