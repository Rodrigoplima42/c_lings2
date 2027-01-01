// Exercício 22: Quando não cabe mais
//
// pegar deve devolver NULL se o pedido não couber. A conta parece certa, mas um
// pedido absurdo de grande dá a volta no size_t, vira um número pequeno e passa.

#include <stdint.h>
#include "teste.h"

#define CAPACIDADE 64

typedef struct {
    char memoria[CAPACIDADE];
    size_t usado;
} Arena;

static void *pegar(Arena *arena, size_t tamanho) {
    if (arena->usado + tamanho > CAPACIDADE) return NULL; // TODO: compare com o que sobra
    void *fatia = arena->memoria + arena->usado;
    arena->usado += tamanho;
    return fatia;
}

int main(void) {
    Arena arena = {0};
    igual(pegar(&arena, 40) != NULL, true);
    igual(pegar(&arena, 30), NULL);
    igual(pegar(&arena, 24) != NULL, true);
    igual(pegar(&arena, 1), NULL);
    igual(pegar(&arena, SIZE_MAX), NULL);
    igual(arena.usado, 64);
}
