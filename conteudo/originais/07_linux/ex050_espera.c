// Exercício 50: O que o filho respondeu
//
// Ao sair, um processo deixa um número para o pai. waitpid entrega esse número
// misturado com outras informações, e é preciso separá-lo.

#include <sys/wait.h>
#include <unistd.h>
#include "teste.h"

/** Um filho faz a conta e responde com o código de saída. */
static int somar_em_outro(int a, int b) {
    pid_t pid = fork();
    if (pid == -1) return -1;
    if (pid == 0) _exit(a + b);

    int estado = 0;
    waitpid(pid, &estado, 0);
    if (!WIFEXITED(estado)) return -1;
    return estado; // TODO: extraia só o código de saída
}

int main(void) {
    igual(somar_em_outro(0, 0), 0);
    igual(somar_em_outro(2, 3), 5);
    igual(somar_em_outro(40, 2), 42);
}
