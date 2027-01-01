// Exercício 29: Dois no mesmo lugar
//
// Textos diferentes podem cair no mesmo lugar da tabela. Cada lugar, ou balde,
// guarda então uma lista ligada. Ao pôr um par novo na frente, a lista que já
// estava lá se perde.

#include "teste.h"

#define BALDES 4

typedef struct Par {
    const char *chave;
    int valor;
    struct Par *proximo;
} Par;

static unsigned balde(const char *chave) {
    unsigned h = 5381;
    for (; *chave != '\0'; chave++) h = h * 33 + (unsigned char)*chave;
    return h % BALDES;
}

static void guardar(Par *tabela[], Par *novo) {
    Par **topo = &tabela[balde(novo->chave)];
    novo->proximo = NULL; // TODO: engate os que já estavam neste balde
    *topo = novo;
}

static int buscar(Par *const tabela[], const char *chave) {
    for (const Par *p = tabela[balde(chave)]; p != NULL; p = p->proximo) {
        if (strcmp(p->chave, chave) == 0) return p->valor;
    }
    return -1;
}

int main(void) {
    Par *tabela[BALDES] = {NULL};
    Par pares[] = {{"ana", 10}, {"beto", 20}, {"caio", 30}, {"davi", 40}, {"eva", 50}, {"fabi", 60}};
    for (int i = 0; i < 6; i++) guardar(tabela, &pares[i]);

    for (int i = 0; i < 6; i++) igual(buscar(tabela, pares[i].chave), (i + 1) * 10);
    igual(buscar(tabela, "gil"), -1);
}
