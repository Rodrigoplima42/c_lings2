// Exercício 48: O motivo que se perdeu
//
// Quando uma chamada ao sistema falha, ela guarda o motivo em errno. Qualquer
// outra chamada pode mudá-lo. Aqui, anotar a falha em um diário apaga o motivo
// antes de alguém olhar.

#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include "teste.h"

static int avisos = 0;

static void anotar(void) {
    avisos++;
    close(-1); // uma chamada qualquer, que também falha e muda o errno
}

/** Devolve 0, ou o motivo de não ter conseguido abrir. */
static int conferir(const char *caminho) {
    int fd = open(caminho, O_RDONLY);
    if (fd == -1) {
        int motivo = errno;
        anotar();
        return motivo;
    }
    close(fd);
    return 0;
}

int main(void) {
    igual(conferir("/"), 0);
    igual(conferir("nao_existe.txt"), ENOENT);
    igual(avisos, 1);
}
