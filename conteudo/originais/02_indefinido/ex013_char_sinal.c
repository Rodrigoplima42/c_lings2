// Exercício 13: A letra que vira número negativo
//
// contar_bytes diz quantas vezes cada byte aparece em um texto. Para isso, usa o
// próprio byte como posição. Só que neste computador um char vai de -128 a 127,
// e as letras com acento ficam na parte negativa.

#include "teste.h"

static void contar_bytes(const char *texto, int contagem[256]) {
    for (; *texto != '\0'; texto++) {
        int posicao = *texto; // TODO: leia o byte como um número de 0 a 255
        if (posicao < 0) posicao = 0;
        contagem[posicao]++;
    }
}

int main(void) {
    int contagem[256] = {0};
    contar_bytes("pé, é, café", contagem);
    igual(contagem['p'], 1);
    igual(contagem[0xC3], 3); // o "é" são dois bytes: C3 e A9
    igual(contagem[0xA9], 3);
    igual(contagem[0], 0);
}
