// Exercício 60: A saída que leva a chave
//
// sacar tranca a conta. Se não há dinheiro, ela volta mais cedo e leva a chave
// embora. Quem tentar depois espera para sempre.

#include <pthread.h>
#include "teste.h"

static int saldo = 50;
static pthread_mutex_t fechadura = PTHREAD_MUTEX_INITIALIZER;

static bool sacar(int valor) {
    bool deu = false;
    pthread_mutex_lock(&fechadura);
    if (valor > saldo) return false; // TODO: não saia com a porta trancada
    saldo -= valor;
    deu = true;
    pthread_mutex_unlock(&fechadura);
    return deu;
}

int main(void) {
    igual(sacar(80), false);
    igual(sacar(30), true);
    igual(sacar(30), false);
    igual(sacar(20), true);
}
