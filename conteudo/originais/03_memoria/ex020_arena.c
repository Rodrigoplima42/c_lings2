// Exercício 20: Uma gaveta para tudo
//
// Uma arena é um pedaço grande de memória de onde se tiram fatias, uma depois da
// outra. Não há free para cada uma: no fim, esvazia-se tudo de uma vez. Aqui, a
// fatia entregue é a errada.

#include "teste.h"

typedef struct {
    char memoria[256];
    size_t usado;
} Arena;

static void *pegar(Arena *arena, size_t tamanho) {
    arena->usado += tamanho; // TODO: guarde o começo da fatia antes de avançar
    return arena->memoria + arena->usado;
}

int main(void) {
    Arena arena = {0};
    char *nome = pegar(&arena, 4);
    char *cidade = pegar(&arena, 6);
    igual(nome - arena.memoria, 0);
    igual(cidade - arena.memoria, 4);
    strcpy(nome, "Ana");
    strcpy(cidade, "Natal");
    igual(nome, "Ana");
    igual(arena.usado, 10);

    arena.usado = 0; // devolve tudo de uma vez
    igual((char *)pegar(&arena, 1) - arena.memoria, 0);
}
