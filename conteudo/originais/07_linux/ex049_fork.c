// Exercício 49: O filho que não sabe a hora de parar
//
// fork cria uma cópia do processo. Os dois continuam da mesma linha: no filho, ele
// devolve 0, e no pai, o número do filho. Aqui, o filho termina a parte dele e
// segue fazendo também a do pai.
//
// Saída esperada:
//   filho: lavo a louça
//   pai: varro a casa

#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    pid_t pid = fork();
    if (pid == -1) return 1;
    if (pid == 0) {
        printf("filho: lavo a louça\n");
        // TODO: o filho acabou, e precisa sair aqui
    }
    waitpid(pid, NULL, 0);
    printf("pai: varro a casa\n");
}
