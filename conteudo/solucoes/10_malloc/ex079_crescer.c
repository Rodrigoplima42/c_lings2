// Exercício 79: Peça 11: quando a área acaba
//
// Sem espaço, o malloc pede outra área ao sistema. As duas entram na mesma lista, mas
// podem estar longe uma da outra. juntar só pode unir dois blocos se eles de fato se
// encostam na memória.

#include "teste.h"

typedef struct Bloco {
    size_t tamanho;
    struct Bloco *proximo;
    size_t livre;
    size_t reserva;
} Bloco;

// Duas áreas, como as que o sistema daria, com algo de outra pessoa entre elas.
static struct {
    _Alignas(16) char area1[128];
    _Alignas(16) char de_outro[32];
    _Alignas(16) char area2[128];
} memoria;

static bool encostam(const Bloco *a, const Bloco *b) {
    return a != NULL && b != NULL && (const char *)(a + 1) + a->tamanho == (const char *)b;
}

static void juntar(Bloco *b) {
    Bloco *vizinho = b->proximo;
    if (!encostam(b, vizinho) || !b->livre || !vizinho->livre) return;
    b->tamanho += sizeof(Bloco) + vizinho->tamanho;
    b->proximo = vizinho->proximo;
}

int main(void) {
    Bloco *a = (Bloco *)memoria.area1, *b = (Bloco *)(memoria.area1 + 64);
    Bloco *c = (Bloco *)memoria.area2;
    *c = (Bloco){.tamanho = 96, .livre = true};
    *b = (Bloco){.tamanho = 32, .livre = true, .proximo = c};
    *a = (Bloco){.tamanho = 32, .livre = true, .proximo = b};

    juntar(a);
    igual(a->tamanho, 96);
    igual(a->proximo == c, true);
    juntar(a);
    igual(a->tamanho, 96);
}
