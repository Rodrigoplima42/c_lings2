// Exercício 17: Os buracos do struct
//
// Jogador tem 13 bytes de dados, mas ocupa 24. Entre os campos sobram buracos,
// porque cada tipo só pode começar em um múltiplo do seu tamanho. Com outra
// ordem, ele cai para 16.

#include "teste.h"

typedef struct {
    bool vivo; // TODO: mude a ordem dos campos para sobrar menos buraco
    double altura;
    int vida;
} Jogador;

int main(void) {
    Jogador ana = {.vivo = true, .altura = 1.7, .vida = 100};
    igual(ana.vida, 100);
    igual(ana.altura, 1.7);
    igual(sizeof(Jogador), 16);
}
