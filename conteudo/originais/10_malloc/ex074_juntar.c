// Exercício 74: Peça 6: juntar com o vizinho
//
// Depois de muitos cortes, a memória livre vira migalhas. Quando dois vizinhos estão
// livres, eles voltam a ser um só. O tamanho já está certo. Falta tirar da lista o
// vizinho que sumiu.

#include "teste.h"

typedef struct Bloco {
    size_t tamanho;
    struct Bloco *proximo;
    size_t livre;
    size_t reserva;
} Bloco;

static _Alignas(16) char area[1024];

/** Junta com o da direita, se os dois estiverem livres. */
static void juntar(Bloco *b) {
    Bloco *vizinho = b->proximo;
    if (vizinho == NULL || !b->livre || !vizinho->livre) return;
    b->tamanho += sizeof(Bloco) + vizinho->tamanho;
    // TODO: o próximo de b agora é outro
}

static Bloco *por(size_t posicao, size_t tamanho, bool livre) {
    Bloco *b = (Bloco *)(area + posicao);
    *b = (Bloco){.tamanho = tamanho, .livre = livre};
    return b;
}

int main(void) {
    Bloco *a = por(0, 32, true), *b = por(64, 64, true), *c = por(160, 16, false);
    a->proximo = b;
    b->proximo = c;

    juntar(a);
    igual(a->tamanho, 128);
    igual(a->proximo == c, true);
    juntar(a); // c está em uso
    igual(a->tamanho, 128);
}
