// Exercício 55: O arquivo como se fosse um array
//
// mmap faz um arquivo aparecer na memória. Ler e escrever nele vira mexer em um
// array. A mudança aqui foi feita, mas em uma cópia só do programa, e não chegou ao
// arquivo.

#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>
#include "teste.h"

static void gritar(const char *caminho, size_t tamanho) {
    int fd = open(caminho, O_RDWR);
    int modo = MAP_PRIVATE; // TODO: as mudanças precisam ir para o arquivo
    char *texto = mmap(NULL, tamanho, PROT_READ | PROT_WRITE, modo, fd, 0);
    close(fd);
    if (texto == MAP_FAILED) exit(1);
    for (size_t i = 0; i < tamanho; i++) {
        if (texto[i] >= 'a' && texto[i] <= 'z') texto[i] -= 32;
    }
    munmap(texto, tamanho);
}

int main(void) {
    int fd = open("aviso.txt", O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (write(fd, "silencio", 8) != 8) return 1;

    gritar("aviso.txt", 8);

    char lido[9] = "";
    if (pread(fd, lido, 8, 0) != 8) return 1;
    close(fd);
    igual(lido, "SILENCIO");
}
