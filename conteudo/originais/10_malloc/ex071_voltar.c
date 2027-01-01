// Exercício 71: Peça 3: dos dados à etiqueta
//
// Para devolver um bloco, é preciso achar o cabeçalho a partir do endereço que o
// usuário tem. É o caminho de volta do bloco + 1.

#include "teste.h"

typedef struct {
    size_t tamanho;
    size_t livre;
} Bloco;

static _Alignas(16) char area[1024];
static size_t usado = 0;

static void *pedir(size_t tamanho) {
    tamanho = (tamanho + 15) / 16 * 16;
    Bloco *bloco = (Bloco *)(area + usado);
    *bloco = (Bloco){.tamanho = tamanho, .livre = false};
    usado += sizeof(Bloco) + tamanho;
    return bloco + 1;
}

static Bloco *cabecalho(void *dados) {
    return dados; // TODO: o cabeçalho fica logo antes
}

static void devolver(void *dados) {
    if (dados != NULL) cabecalho(dados)->livre = true;
}

int main(void) {
    int *notas = pedir(3 * sizeof *notas);
    char *nome = pedir(40);
    notas[0] = 7;
    igual(cabecalho(notas)->tamanho, 16);
    igual(cabecalho(nome)->tamanho, 48);

    devolver(nome);
    devolver(NULL);
    igual(cabecalho(nome)->livre, 1);
    igual(cabecalho(notas)->livre, 0);
    igual(notas[0], 7);
}
