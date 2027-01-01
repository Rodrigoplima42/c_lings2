// Exercício 18: Onde começa cada campo
//
// Uma tabela diz em que byte começa cada campo, e com ela uma função só lê
// qualquer um deles pelo nome. Alguém contou os bytes na mão e esqueceu o
// buraco que fica depois do char.

#include <stddef.h>
#include "teste.h"

typedef struct {
    char letra;
    int largura;
    int altura;
} Tecla;

static const struct {
    const char *nome;
    size_t posicao;
} campos[] = {
    {"largura", 1}, // TODO: deixe o compilador dizer a posição dos dois
    {"altura", 5},
};

static int ler_campo(const Tecla *tecla, const char *nome) {
    for (size_t i = 0; i < 2; i++) {
        if (strcmp(campos[i].nome, nome) != 0) continue;
        int valor;
        memcpy(&valor, (const char *)tecla + campos[i].posicao, sizeof valor);
        return valor;
    }
    return -1;
}

int main(void) {
    Tecla enter = {.letra = '\n', .largura = 30, .altura = 12};
    igual(ler_campo(&enter, "largura"), 30);
    igual(ler_campo(&enter, "altura"), 12);
    igual(ler_campo(&enter, "peso"), -1);
}
