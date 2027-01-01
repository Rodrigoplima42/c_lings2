// Exercício 63: Ler e escrever sem ninguém no meio
//
// Para um simples contador, um mutex é demais. Um _Atomic garante que cada leitura
// e cada escrita saem inteiras. Mas ler e depois escrever são duas operações, e há
// espaço entre elas.

#include <pthread.h>
#include <stdatomic.h>
#include <unistd.h>
#include "teste.h"

static atomic_int visitas = 0;

static void *visitar(void *dado) {
    int lido = atomic_load(&visitas); // TODO: faça a soma em uma operação só
    usleep(50000);
    atomic_store(&visitas, lido + 1);
    return dado;
}

int main(void) {
    pthread_t t[4];
    for (int i = 0; i < 4; i++) pthread_create(&t[i], NULL, visitar, NULL);
    for (int i = 0; i < 4; i++) pthread_join(t[i], NULL);
    igual(atomic_load(&visitas), 4);
}
