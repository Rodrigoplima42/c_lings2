// Exercício 72: Peça 4: usar de novo
//
// Antes de gastar memória nova, pedir procura um bloco devolvido. Ele precisa
// estar livre, e também precisa ter espaço suficiente. Falta a segunda parte.

#include "teste.h"

typedef struct Bloco {
    size_t tamanho;
    struct Bloco *proximo; // o vizinho da direita, livre ou não
    size_t livre;
    size_t reserva;
} Bloco;

static _Alignas(16) char area[1024];
static size_t usado = 0;
static Bloco *primeiro = NULL, *ultimo = NULL;

static Bloco *procurar(size_t tamanho) {
    for (Bloco *b = primeiro; b != NULL; b = b->proximo) {
        if (b->livre) return b; // TODO: e se for pequeno demais?
    }
    return NULL;
}

static void *pedir(size_t tamanho) {
    tamanho = (tamanho + 15) / 16 * 16;
    Bloco *b = procurar(tamanho);
    if (b == NULL) {
        b = (Bloco *)(area + usado);
        usado += sizeof(Bloco) + tamanho;
        *b = (Bloco){.tamanho = tamanho};
        if (ultimo == NULL) primeiro = b;
        else ultimo->proximo = b;
        ultimo = b;
    }
    b->livre = false;
    return b + 1;
}

static void devolver(void *dados) {
    if (dados != NULL) ((Bloco *)dados - 1)->livre = true;
}

int main(void) {
    char *a = pedir(16), *b = pedir(64), *c = pedir(16);
    strcpy(c, "fico");
    devolver(a);
    devolver(b);

    char *d = pedir(60);
    igual(d == b, true);
    memset(d, 'x', 60);
    igual(pedir(10) == a, true);
    igual(c, "fico");
}
