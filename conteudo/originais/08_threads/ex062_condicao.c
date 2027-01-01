// Exercício 62: Acordar não é garantia
//
// Duas threads esperam por uma senha. Chega uma só, e as duas são acordadas. A
// primeira a leva. A segunda não olha de novo, e leva uma senha que não existe.

#include <pthread.h>
#include <unistd.h>
#include "teste.h"

static int senhas = 0, atendidos = 0, menor = 0;
static pthread_mutex_t fechadura = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t chegou = PTHREAD_COND_INITIALIZER;

static void *esperar_senha(void *dado) {
    pthread_mutex_lock(&fechadura);
    if (senhas == 0) pthread_cond_wait(&chegou, &fechadura); // TODO: olhe de novo ao acordar
    senhas--;
    atendidos++;
    if (senhas < menor) menor = senhas;
    pthread_mutex_unlock(&fechadura);
    return dado;
}

static void entregar(void) {
    usleep(50000);
    pthread_mutex_lock(&fechadura);
    senhas++;
    pthread_cond_broadcast(&chegou); // acorda todas
    pthread_mutex_unlock(&fechadura);
}

int main(void) {
    pthread_t a, b;
    pthread_create(&a, NULL, esperar_senha, NULL);
    pthread_create(&b, NULL, esperar_senha, NULL);
    entregar();
    entregar();
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    igual(atendidos, 2);
    igual(menor, 0);
}
