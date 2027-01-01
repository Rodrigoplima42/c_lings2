// Exercício 21: A fatia no lugar certo
//
// A arena agora mistura textos e números. Depois de um texto de 3 letras, a
// próxima fatia começaria no byte 3, onde um double não pode ficar. É preciso
// pular até o próximo múltiplo de 8.
//
// Opções do gcc: -fsanitize=alignment

#include <stdalign.h>
#include "teste.h"

typedef struct {
    alignas(16) char memoria[256];
    size_t usado;
} Arena;

static size_t alinhar(size_t posicao) {
    return posicao; // TODO: o próximo múltiplo de 8
}

static void *pegar(Arena *arena, size_t tamanho) {
    size_t inicio = alinhar(arena->usado);
    arena->usado = inicio + tamanho;
    return arena->memoria + inicio;
}

int main(void) {
    Arena arena = {0};
    char *sigla = pegar(&arena, 3);
    double *preco = pegar(&arena, sizeof *preco);
    strcpy(sigla, "RN");
    *preco = 2.5;
    igual(*preco, 2.5);
    igual(alinhar(0), 0);
    igual(alinhar(8), 8);
    igual(alinhar(9), 16);
}
