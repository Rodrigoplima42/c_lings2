// Exercício 47: Gravar por cima do que havia
//
// No Linux, um arquivo aberto é um número, o descritor. salvar troca o conteúdo de
// um arquivo. Quando o texto novo é mais curto que o antigo, o fim do antigo
// continua lá.

#include <fcntl.h>
#include <unistd.h>
#include "teste.h"

static void salvar(const char *caminho, const char *texto) {
    int fd = open(caminho, O_WRONLY | O_CREAT, 0644); // TODO: esvazie o arquivo ao abrir
    if (fd == -1) exit(1);
    if (write(fd, texto, strlen(texto)) == -1) exit(1);
    close(fd);
}

static const char *ler(const char *caminho) {
    static char texto[64];
    int fd = open(caminho, O_RDONLY);
    ssize_t n = read(fd, texto, sizeof texto - 1);
    close(fd);
    texto[n < 0 ? 0 : n] = '\0';
    return texto;
}

int main(void) {
    salvar("recado.txt", "volto depois do almoço");
    igual(ler("recado.txt"), "volto depois do almoço");
    salvar("recado.txt", "voltei");
    igual(ler("recado.txt"), "voltei");
}
