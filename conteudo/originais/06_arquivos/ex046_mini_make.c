// Exercício 46: O que precisa ser refeito
//
// O make compara datas: se um arquivo de origem é mais novo que o resultado, o
// resultado precisa ser refeito. Esta função faz a mesma pergunta, mas responde ao
// contrário.

#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include "teste.h"

static bool precisa_refazer(const char *resultado, const char *origem) {
    struct stat r, o;
    if (stat(origem, &o) != 0) return false; // sem origem, não há o que fazer
    if (stat(resultado, &r) != 0) return true; // ainda não existe
    return r.st_mtime > o.st_mtime; // TODO: qual dos dois precisa ser o mais novo?
}

static void criar(const char *nome, time_t data) {
    close(open(nome, O_CREAT | O_WRONLY, 0644));
    utimensat(AT_FDCWD, nome, (struct timespec[]){{data, 0}, {data, 0}}, 0);
}

int main(void) {
    criar("conta.c", 1000);
    igual(precisa_refazer("conta.o", "conta.c"), true);

    criar("conta.o", 2000);
    igual(precisa_refazer("conta.o", "conta.c"), false);

    criar("conta.c", 3000);
    igual(precisa_refazer("conta.o", "conta.c"), true);
}
