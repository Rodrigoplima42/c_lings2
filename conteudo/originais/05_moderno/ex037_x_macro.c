// Exercício 37: Uma lista, duas tabelas
//
// Os estados de um jogo aparecem em um enum e em uma lista de nomes. Alguém
// acrescentou PAUSADO no enum e esqueceu o nome. Com uma X-macro, as duas coisas
// saem da mesma lista. O enum já usa. Falta a outra.

#include "teste.h"

#define ESTADOS \
    X(MENU)     \
    X(JOGANDO)  \
    X(PAUSADO)  \
    X(FIM)

typedef enum {
#define X(nome) nome,
    ESTADOS
#undef X
} Estado;

static const char *const nomes[] = {
    "MENU", "JOGANDO", "FIM", NULL // TODO: gere esta lista a partir de ESTADOS
};

int main(void) {
    igual(nomes[MENU], "MENU");
    igual(nomes[PAUSADO], "PAUSADO");
    igual(nomes[FIM], "FIM");
    igual(sizeof nomes / sizeof nomes[0], 4);
}
