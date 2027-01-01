// Exercício 19: O struct que cresce no fim
//
// Mensagem guarda o tamanho e, colado nele, o próprio texto. Assim, um malloc só
// pede tudo de uma vez. Falta pedir também o espaço do texto.

#include "teste.h"

typedef struct {
    size_t tamanho;
    char texto[]; // sem tamanho: é o que vier depois
} Mensagem;

static Mensagem *criar(const char *texto) {
    size_t tamanho = strlen(texto);
    Mensagem *nova = malloc(sizeof *nova); // TODO: falta o espaço do texto
    if (nova == NULL) return NULL;
    nova->tamanho = tamanho;
    memcpy(nova->texto, texto, tamanho + 1);
    return nova;
}

int main(void) {
    Mensagem *oi = criar("bom dia, turma");
    igual(oi->tamanho, 14);
    igual(oi->texto, "bom dia, turma");
    free(oi);
}
