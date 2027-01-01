// Exercício 53: Trocar a saída de lugar
//
// É assim que o shell faz "echo oi > saida.txt": no filho, o descritor 1, a saída,
// passa a ser o arquivo. Os dois argumentos de dup2 estão trocados.

#include <fcntl.h>
#include <sys/wait.h>
#include <unistd.h>
#include "teste.h"

int main(void) {
    pid_t pid = fork();
    if (pid == -1) return 1;
    if (pid == 0) {
        int fd = open("saida.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
        dup2(1, fd); // TODO: quem deve virar cópia de quem?
        close(fd);
        execlp("echo", "echo", "oi", (char *)NULL);
        _exit(127);
    }
    waitpid(pid, NULL, 0);

    char texto[16] = "";
    int fd = open("saida.txt", O_RDONLY);
    if (read(fd, texto, sizeof texto - 1) == -1) return 1;
    close(fd);
    igual(texto, "oi\n");
}
