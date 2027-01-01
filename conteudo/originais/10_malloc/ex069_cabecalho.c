// Exercício 69: Peça 1: a etiqueta antes dos dados
//
// Começa aqui o projeto final: o seu próprio malloc. A memória é um array grande.
// Cada pedido ganha uma etiqueta com o tamanho, o cabeçalho, e logo depois dela
// vêm os dados. pedir está entregando a etiqueta, e não os dados.

#include "teste.h"

typedef struct {
    size_t tamanho;
    size_t reserva; // para o cabeçalho ter 16 bytes
} Bloco;

static _Alignas(16) char area[1024];
static size_t usado = 0;

static void *pedir(size_t tamanho) {
    Bloco *bloco = (Bloco *)(area + usado);
    bloco->tamanho = tamanho;
    usado += sizeof(Bloco) + tamanho;
    return bloco; // TODO: entregue o que vem depois do cabeçalho
}

int main(void) {
    char *nome = pedir(16);
    igual(nome - area, 16);
    strcpy(nome, "Ana");
    igual(((Bloco *)area)->tamanho, 16);

    char *cidade = pedir(32);
    igual(cidade - area, 48);
    strcpy(cidade, "Natal");
    igual(nome, "Ana");
}
