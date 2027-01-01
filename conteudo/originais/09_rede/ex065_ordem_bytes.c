// Exercício 65: A ordem dos bytes na rede
//
// Na memória deste computador, o byte menos importante vem primeiro. Na rede, o
// combinado é o contrário. Uma porta escrita sem converter chega como outra
// porta.

#include <arpa/inet.h>
#include <netinet/in.h>
#include "teste.h"

static struct sockaddr_in endereco(const char *ip, int porta) {
    struct sockaddr_in e = {.sin_family = AF_INET};
    e.sin_port = porta; // TODO: converta para a ordem da rede
    inet_pton(AF_INET, ip, &e.sin_addr);
    return e;
}

int main(void) {
    struct sockaddr_in e = endereco("127.0.0.1", 8080); // 8080 é 31 * 256 + 144
    const unsigned char *bytes = (const unsigned char *)&e.sin_port;
    igual(bytes[0], 31);
    igual(bytes[1], 144);
    igual(ntohs(e.sin_port), 8080);
}
