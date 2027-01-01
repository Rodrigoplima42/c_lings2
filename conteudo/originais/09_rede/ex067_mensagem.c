// Exercício 67: Onde acaba cada mensagem
//
// Uma conexão TCP é um fluxo de bytes, sem divisão entre as mensagens. Por isso
// cada uma vai com o tamanho na frente. ler_mensagem lê o tamanho e o ignora, e
// leva junto o começo da mensagem seguinte.

#include <sys/socket.h>
#include <unistd.h>
#include "teste.h"

static void enviar(int fd, const char *texto) {
    unsigned char tamanho = strlen(texto);
    if (write(fd, &tamanho, 1) != 1 || write(fd, texto, tamanho) != tamanho) exit(1);
}

static void ler_mensagem(int fd, char destino[256]) {
    unsigned char tamanho = 0;
    if (read(fd, &tamanho, 1) != 1) exit(1);
    ssize_t n = read(fd, destino, 255); // TODO: leia só o que é desta mensagem
    destino[n > 0 ? n : 0] = '\0';
}

int main(void) {
    int pontas[2];
    if (socketpair(AF_UNIX, SOCK_STREAM, 0, pontas) == -1) return 1;
    enviar(pontas[0], "bom dia");
    enviar(pontas[0], "tchau");

    char lida[256];
    ler_mensagem(pontas[1], lida);
    igual(lida, "bom dia");
    ler_mensagem(pontas[1], lida);
    igual(lida, "tchau");
    close(pontas[0]);
    close(pontas[1]);
}
