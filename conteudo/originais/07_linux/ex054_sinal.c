// Exercício 54: A variável que o laço não relê
//
// Um alarme toca depois de um décimo de segundo e muda parar. O laço deveria ver
// isso e acabar. Com -O2, o gcc nota que nada no laço muda parar, e só a lê uma
// vez.
//
// Opções do gcc: -O2

#include <signal.h>
#include <sys/time.h>
#include "teste.h"

static int parar = 0; // TODO: avise que ela pode mudar a qualquer momento

static void ao_tocar(int sinal) {
    (void)sinal;
    parar = 1;
}

int main(void) {
    signal(SIGALRM, ao_tocar);
    setitimer(ITIMER_REAL, &(struct itimerval){.it_value = {.tv_usec = 100000}}, NULL);

    while (!parar) {
        // trabalhando...
    }
    igual(parar, 1);
}
