// Exercício 23: Vagas do mesmo tamanho
//
// Um pool guarda vagas iguais. As livres formam uma lista ligada que mora dentro
// das próprias vagas, sem gastar nada a mais. Ao devolver uma vaga, falta
// engatá-la nas outras livres.

#include "teste.h"

typedef union Vaga {
    union Vaga *proxima; // enquanto está livre
    double valor;        // enquanto está em uso
} Vaga;

typedef struct {
    Vaga vagas[3];
    Vaga *livres;
} Pool;

static void devolver(Pool *pool, Vaga *vaga) {
    vaga->proxima = NULL; // TODO: ela precisa levar às outras livres
    pool->livres = vaga;
}

static Vaga *pegar(Pool *pool) {
    Vaga *vaga = pool->livres;
    if (vaga != NULL) pool->livres = vaga->proxima;
    return vaga;
}

int main(void) {
    Pool pool = {.livres = NULL};
    for (int i = 0; i < 3; i++) devolver(&pool, &pool.vagas[i]);

    Vaga *a = pegar(&pool), *b = pegar(&pool), *c = pegar(&pool);
    igual(a != NULL && b != NULL && c != NULL, true);
    igual(pegar(&pool) == NULL, true);
    b->valor = 2.5;
    igual(b->valor, 2.5);

    devolver(&pool, b);
    igual(pegar(&pool) == b, true);
}
