// Exercício 59: Dois saques ao mesmo tempo
//
// Duas threads somam 10 ao saldo. Cada uma lê, pensa um pouco e escreve. Se as
// duas leem antes de qualquer uma escrever, uma soma se perde. Um mutex deixa
// entrar uma por vez. A fechadura existe, e falta usá-la.

#include <pthread.h>
#include <unistd.h>
#include "teste.h"

static int saldo = 0;
static pthread_mutex_t fechadura = PTHREAD_MUTEX_INITIALIZER;

static void *depositar(void *dado) {
    (void)dado;
    pthread_mutex_lock(&fechadura);
    int lido = saldo;
    usleep(50000);
    saldo = lido + 10;
    pthread_mutex_unlock(&fechadura);
    return NULL;
}

int main(void) {
    pthread_t a, b;
    pthread_create(&a, NULL, depositar, NULL);
    pthread_create(&b, NULL, depositar, NULL);
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    pthread_mutex_lock(&fechadura);
    igual(saldo, 20);
    pthread_mutex_unlock(&fechadura);
}
