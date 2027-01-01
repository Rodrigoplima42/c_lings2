// Exercício 70: Peça 2: tamanhos redondos
//
// Pedir 3 bytes faz o próximo cabeçalho começar em um endereço torto. Se todo
// tamanho for arredondado para um múltiplo de 16, tudo fica sempre no lugar.
//
// Opções do gcc: -fsanitize=alignment

#include "teste.h"

typedef struct {
    size_t tamanho;
    size_t reserva;
} Bloco;

static _Alignas(16) char area[1024];
static size_t usado = 0;

static void *pedir(size_t tamanho) {
    // TODO: suba o tamanho até o próximo múltiplo de 16
    Bloco *bloco = (Bloco *)(area + usado);
    bloco->tamanho = tamanho;
    usado += sizeof(Bloco) + tamanho;
    return bloco + 1;
}

int main(void) {
    char *sigla = pedir(3);
    double *preco = pedir(sizeof *preco);
    strcpy(sigla, "RN");
    *preco = 9.9;
    igual(sigla, "RN");
    igual(*preco, 9.9);
    igual((char *)preco - area, 48);
    igual(usado, 64);
}
