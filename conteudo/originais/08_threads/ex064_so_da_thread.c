// Exercício 64: Um rascunho para cada uma
//
// formatar escreve em um array static e devolve o endereço dele. Com uma thread
// só, tudo bem. Com duas, uma escreve por cima do que a outra ainda vai ler.

#include <pthread.h>
#include <unistd.h>
#include "teste.h"

static const char *formatar(int centavos) {
    static char texto[32]; // TODO: cada thread precisa do seu
    snprintf(texto, sizeof texto, "R$ %d,%02d", centavos / 100, centavos % 100);
    return texto;
}

typedef struct {
    int centavos, espera;
    char lido[32];
} Caixa;

static void *atender(void *dado) {
    Caixa *caixa = dado;
    usleep(caixa->espera);
    const char *texto = formatar(caixa->centavos);
    usleep(100000); // enquanto isso, a outra thread também usa formatar
    snprintf(caixa->lido, sizeof caixa->lido, "%s", texto);
    return NULL;
}

int main(void) {
    static Caixa a = {.centavos = 1050}, b = {.centavos = 299, .espera = 50000};
    pthread_t ta, tb;
    pthread_create(&ta, NULL, atender, &a);
    pthread_create(&tb, NULL, atender, &b);
    pthread_join(ta, NULL);
    pthread_join(tb, NULL);
    igual(a.lido, "R$ 10,50");
    igual(b.lido, "R$ 2,99");
}
