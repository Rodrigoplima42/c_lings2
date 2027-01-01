// Exercício 24: O último apaga a luz
//
// Dois donos dividem o mesmo texto. Um contador diz quantos o estão usando, e
// quem solta por último faz o free. Aqui, o primeiro que solta já apaga tudo.

#include "teste.h"

typedef struct {
    int donos;
    char texto[16];
} Dividido;

static Dividido *criar(const char *texto) {
    Dividido *novo = malloc(sizeof *novo);
    novo->donos = 1;
    snprintf(novo->texto, sizeof novo->texto, "%s", texto);
    return novo;
}

static Dividido *segurar(Dividido *d) {
    d->donos++;
    return d;
}

static void soltar(Dividido *d) {
    d->donos--;
    free(d); // TODO: só se não sobrou nenhum dono
}

int main(void) {
    Dividido *ana = criar("carona");
    Dividido *beto = segurar(ana);
    igual(beto->donos, 2);

    soltar(ana);
    igual(beto->texto, "carona");
    igual(beto->donos, 1);
    soltar(beto);
}
