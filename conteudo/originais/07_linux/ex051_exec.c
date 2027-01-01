// Exercício 51: O nome do programa também conta
//
// execvp troca o programa do processo por outro. O array leva os argumentos, e o
// primeiro é o nome do próprio programa. Sem ele, "bom dia" some.
//
// Saída esperada:
//   bom dia
//   pronto

#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void) {
    pid_t pid = fork();
    if (pid == -1) return 1;
    if (pid == 0) {
        char *argumentos[] = {"bom dia", NULL}; // TODO: falta o primeiro
        execvp("echo", argumentos);
        _exit(127); // só chega aqui se o exec falhar
    }
    waitpid(pid, NULL, 0);
    printf("pronto\n");
}
