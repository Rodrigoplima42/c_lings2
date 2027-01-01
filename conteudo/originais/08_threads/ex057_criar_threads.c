// Exercício 57: Cada uma com o seu número
//
// Três threads recebem o endereço do próprio número e guardam o dobro dele. Só que
// todas receberam o endereço da mesma variável, e quando vão ler, ela já mudou.

#include <pthread.h>
#include <unistd.h>
#include "teste.h"

static int dobros[3];

static void *dobrar(void *dado) {
    usleep(50000); // demora um pouco para começar
    int n = *(int *)dado;
    if (n < 3) dobros[n] = n * 2 + 10;
    return NULL;
}

int main(void) {
    pthread_t threads[3];
    int numeros[3] = {0, 1, 2};
    int i;
    for (i = 0; i < 3; i++) {
        pthread_create(&threads[i], NULL, dobrar, &i); // TODO: dê a cada uma o seu número
    }
    for (int j = 0; j < 3; j++) pthread_join(threads[j], NULL);

    igual(i, 3);
    igual(dobros[0], 10);
    igual(dobros[1], 12);
    igual(dobros[2], 14);
}
