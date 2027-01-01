// Exercício 40: Parâmetros com nome
//
// conectar tem várias opções, e quase sempre se quer o valor comum. Uma macro com
// um struct permite escrever só o que muda: conectar(.porta = 8080). Faltam os
// valores comuns.

#include "teste.h"

typedef struct {
    int porta;
    int tentativas;
    bool segura;
} Opcoes;

static int ultima_porta, ultimas_tentativas;

static void conectar_com(Opcoes o) {
    ultima_porta = o.porta;
    ultimas_tentativas = o.tentativas;
}

// TODO: antes do que foi pedido, ponha os valores comuns: porta 80 e 3 tentativas
#define conectar(...) conectar_com((Opcoes){.porta = 80, .tentativas = 3, __VA_ARGS__})

int main(void) {
    conectar(.porta = 8080);
    igual(ultima_porta, 8080);
    igual(ultimas_tentativas, 3);

    conectar(.segura = true, .tentativas = 1);
    igual(ultima_porta, 80);
    igual(ultimas_tentativas, 1);
}
