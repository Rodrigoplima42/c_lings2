// Exercício 68: A linha em branco
//
// Uma resposta da web tem um cabeçalho e um corpo. O que separa os dois é uma linha
// vazia. Sem ela, o navegador não sabe onde começa a página.

#include "teste.h"

static void responder(char *destino, size_t cabe, const char *corpo) {
    snprintf(destino, cabe,
             "HTTP/1.1 200 OK\r\n"
             "Content-Type: text/plain; charset=utf-8\r\n"
             "Content-Length: %zu\r\n" // TODO: falta a linha vazia
             "%s",
             strlen(corpo), corpo);
}

/** O que um navegador faz: procura a linha vazia e lê o corpo depois dela. */
static const char *achar_corpo(const char *resposta) {
    const char *fim = strstr(resposta, "\r\n\r\n");
    return fim == NULL ? NULL : fim + 4;
}

int main(void) {
    char resposta[256];
    responder(resposta, sizeof resposta, "Olá, mundo!");
    igual(strncmp(resposta, "HTTP/1.1 200 OK\r\n", 17), 0);
    igual(strstr(resposta, "Content-Length: 12\r\n") != NULL, true);
    igual(achar_corpo(resposta), "Olá, mundo!");
}
