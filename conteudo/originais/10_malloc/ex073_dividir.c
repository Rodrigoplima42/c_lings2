// Exercício 73: Peça 5: não entregar demais
//
// Um pedido de 16 bytes encontrou um bloco livre de 256. Entregar tudo seria um
// desperdício, então o bloco é cortado em dois. A conta do que sobra esqueceu que o
// pedaço novo também precisa de um cabeçalho.

#include "teste.h"

typedef struct Bloco {
    size_t tamanho;
    struct Bloco *proximo;
    size_t livre;
    size_t reserva;
} Bloco;

static _Alignas(16) char area[sizeof(Bloco) + 256];

/** Corta o bloco, se o que sobrar der para um cabeçalho e mais alguma coisa. */
static void dividir(Bloco *b, size_t tamanho) {
    if (b->tamanho < tamanho + sizeof(Bloco) + 16) return;
    Bloco *resto = (Bloco *)((char *)(b + 1) + tamanho);
    resto->tamanho = b->tamanho - tamanho; // TODO: desconte também o cabeçalho novo
    resto->livre = true;
    resto->proximo = b->proximo;
    b->tamanho = tamanho;
    b->proximo = resto;
}

int main(void) {
    Bloco *b = (Bloco *)area;
    *b = (Bloco){.tamanho = 256, .livre = true};

    dividir(b, 16);
    igual(b->tamanho, 16);
    Bloco *resto = b->proximo;
    igual((char *)resto - area, 48);
    igual(resto->tamanho, 208);
    igual((char *)(resto + 1) + resto->tamanho == area + sizeof area, true);

    dividir(resto, 200); // sobrariam 8: não vale a pena
    igual(resto->tamanho, 208);
}
