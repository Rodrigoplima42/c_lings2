// Exercício 56: O read que devolve menos
//
// O filho escreve "bom dia" em dois pedaços, com uma pausa no meio. Um read
// entrega o que já chegou, e não o que você pediu. ler_tudo precisa insistir.

#include <sys/wait.h>
#include <unistd.h>
#include "teste.h"

/** Lê até encher, ou até acabar. Devolve quantos bytes leu. */
static size_t ler_tudo(int fd, char *destino, size_t tamanho) {
    size_t lidos = 0;
    while (lidos < tamanho) {
        ssize_t n = read(fd, destino + lidos, tamanho - lidos);
        if (n <= 0) break;
        lidos += n;
    }
    return lidos;
}

int main(void) {
    int cano[2];
    if (pipe(cano) == -1) return 1;
    pid_t pid = fork();
    if (pid == -1) return 1;
    if (pid == 0) {
        if (write(cano[1], "bom ", 4) != 4) _exit(1);
        usleep(100000);
        if (write(cano[1], "dia", 3) != 3) _exit(1);
        _exit(0);
    }
    close(cano[1]);

    char texto[16] = "";
    igual(ler_tudo(cano[0], texto, 15), 7);
    igual(texto, "bom dia");
    close(cano[0]);
    waitpid(pid, NULL, 0);
}
