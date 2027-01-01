// Exercício 75: Peça 7: olhar também para trás
//
// devolver junta o bloco com o da direita. Se quem estava livre era o da esquerda,
// os dois continuam separados. Agora cada bloco sabe também quem é o anterior, e
// falta usar isso.

#include "teste.h"

typedef struct Bloco {
    size_t tamanho;
    struct Bloco *anterior, *proximo;
    size_t livre;
} Bloco;

static _Alignas(16) char area[512];

static void juntar(Bloco *b) {
    Bloco *vizinho = b->proximo;
    if (vizinho == NULL || !b->livre || !vizinho->livre) return;
    b->tamanho += sizeof(Bloco) + vizinho->tamanho;
    b->proximo = vizinho->proximo;
    if (b->proximo != NULL) b->proximo->anterior = b;
}

static void devolver(void *dados) {
    Bloco *b = (Bloco *)dados - 1;
    b->livre = true;
    juntar(b);
    // TODO: se existir um anterior, ele também pode se juntar a este
}

int main(void) {
    Bloco *b[4]; // quatro blocos de 32 bytes, todos em uso
    for (int i = 0; i < 4; i++) {
        b[i] = (Bloco *)(area + i * 64);
        *b[i] = (Bloco){.tamanho = 32};
        if (i > 0) {
            b[i]->anterior = b[i - 1];
            b[i - 1]->proximo = b[i];
        }
    }
    devolver(b[0] + 1);
    devolver(b[1] + 1);
    igual(b[0]->tamanho, 96);
    igual(b[0]->proximo == b[2], true);
    devolver(b[3] + 1);
    devolver(b[2] + 1);
    igual(b[0]->tamanho, 224);
    igual(b[0]->proximo == NULL, true);
}
