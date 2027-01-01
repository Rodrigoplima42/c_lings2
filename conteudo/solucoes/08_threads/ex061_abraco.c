// Exercício 61: Um espera o outro, para sempre
//
// Ana transfere para Beto enquanto Beto transfere para Ana. Cada thread tranca a
// conta de quem paga e vai trancar a outra, que já está trancada. Se todas
// trancarem na mesma ordem, isso não acontece.

#include <pthread.h>
#include <unistd.h>
#include "teste.h"

typedef struct {
    int numero, saldo;
    pthread_mutex_t fechadura;
} Conta;

static Conta ana = {1, 100, PTHREAD_MUTEX_INITIALIZER};
static Conta beto = {2, 100, PTHREAD_MUTEX_INITIALIZER};

static void transferir(Conta *de, Conta *para, int valor) {
    Conta *primeira = de->numero < para->numero ? de : para;
    Conta *segunda = primeira == de ? para : de;
    pthread_mutex_lock(&primeira->fechadura);
    usleep(50000);
    pthread_mutex_lock(&segunda->fechadura);
    de->saldo -= valor;
    para->saldo += valor;
    pthread_mutex_unlock(&segunda->fechadura);
    pthread_mutex_unlock(&primeira->fechadura);
}

static void *ida(void *d) { transferir(&ana, &beto, 30); return d; }
static void *volta(void *d) { transferir(&beto, &ana, 10); return d; }

int main(void) {
    pthread_t a, b;
    pthread_create(&a, NULL, ida, NULL);
    pthread_create(&b, NULL, volta, NULL);
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    igual(ana.saldo, 80);
    igual(beto.saldo, 120);
}
