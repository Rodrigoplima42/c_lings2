// Exercício 66: O telefone da recepção
//
// Um servidor usa dois sockets: um que só recebe ligações, e outro, novo, para
// conversar com cada cliente. Este tentou conversar pelo primeiro.

#include <arpa/inet.h>
#include <ctype.h>
#include <netinet/in.h>
#include <pthread.h>
#include <unistd.h>
#include "teste.h"

static void *servir(void *dado) {
    int ouvinte = *(int *)dado;
    int cliente = accept(ouvinte, NULL, NULL);
    char pedido[32];
    ssize_t n = read(ouvinte, pedido, sizeof pedido); // TODO: por qual dos dois se conversa?
    for (ssize_t i = 0; i < n; i++) pedido[i] = toupper((unsigned char)pedido[i]);
    if (n > 0) n = write(cliente, pedido, n);
    close(cliente);
    return NULL;
}

int main(void) {
    int ouvinte = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in e = {.sin_family = AF_INET, .sin_addr.s_addr = htonl(INADDR_LOOPBACK)};
    socklen_t tamanho = sizeof e;
    if (bind(ouvinte, (struct sockaddr *)&e, sizeof e) == -1) return 1;
    if (listen(ouvinte, 5) == -1) return 1;
    getsockname(ouvinte, (struct sockaddr *)&e, &tamanho); // a porta que o sistema escolheu

    pthread_t thread;
    pthread_create(&thread, NULL, servir, &ouvinte);

    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (connect(fd, (struct sockaddr *)&e, sizeof e) == -1) return 1;
    if (write(fd, "oi, servidor", 12) != 12) return 1;
    char resposta[32] = "";
    ssize_t n = read(fd, resposta, sizeof resposta - 1);
    close(fd);
    pthread_join(thread, NULL);
    close(ouvinte);
    igual(n > 0, true);
    igual(resposta, "OI, SERVIDOR");
}
