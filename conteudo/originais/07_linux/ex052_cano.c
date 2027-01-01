// Exercício 52: O cano que nunca seca
//
// Um pipe é um cano: o que entra por uma ponta sai pela outra. O leitor só sabe que
// acabou quando todas as pontas de entrada estão fechadas. O pai esqueceu a dele, e
// espera para sempre.

#include <sys/wait.h>
#include <unistd.h>
#include "teste.h"

int main(void) {
    int cano[2]; // cano[0] é para ler, cano[1] é para escrever
    if (pipe(cano) == -1) return 1;

    pid_t pid = fork();
    if (pid == -1) return 1;
    if (pid == 0) {
        close(cano[0]);
        if (write(cano[1], "oi, pai", 7) != 7) _exit(1);
        _exit(0);
    }

    // TODO: o pai não escreve, e precisa fechar a ponta de escrever dele
    char texto[32] = "";
    size_t lidos = 0;
    ssize_t n;
    while ((n = read(cano[0], texto + lidos, sizeof texto - 1 - lidos)) > 0) lidos += n;
    close(cano[0]);
    waitpid(pid, NULL, 0);

    igual(texto, "oi, pai");
}
