// Exercício 8: Tirar da lista sem caso especial
//
// remover tira um número de uma lista ligada. Em vez de guardar o nó anterior,
// ela guarda onde está a seta que leva ao nó atual. Assim, tirar o primeiro é
// igual a tirar outro qualquer. Falta a linha que avança.

#include "teste.h"

typedef struct No {
    int valor;
    struct No *proximo;
} No;

static void remover(No **seta, int valor) {
    while (*seta != NULL && (*seta)->valor != valor) {
        *seta = (*seta)->proximo; // TODO: isto muda a lista, em vez de andar por ela
    }
    if (*seta != NULL) *seta = (*seta)->proximo;
}

static int somar(const No *no) {
    return no == NULL ? 0 : no->valor + somar(no->proximo);
}

int main(void) {
    No c = {30, NULL}, b = {20, &c}, a = {10, &b};
    No *lista = &a;
    remover(&lista, 20);
    igual(somar(lista), 40);
    remover(&lista, 10);
    igual(somar(lista), 30);
    remover(&lista, 99);
    igual(somar(lista), 30);
}
