// Exercício 58: Ler antes de ficar pronto
//
// A conta é feita em outra thread, e leva um décimo de segundo. O main criou a
// thread e já foi ler o resultado, que ainda não existe.

#include <pthread.h>
#include <unistd.h>
#include "teste.h"

typedef struct {
    int ate;
    long soma;
} Conta;

static void *somar(void *dado) {
    Conta *conta = dado;
    usleep(100000);
    for (int i = 1; i <= conta->ate; i++) conta->soma += i;
    return NULL;
}

int main(void) {
    static Conta conta = {.ate = 1000};
    pthread_t thread;
    pthread_create(&thread, NULL, somar, &conta);
    // TODO: espere a thread terminar
    igual(conta.soma, 500500);
}
