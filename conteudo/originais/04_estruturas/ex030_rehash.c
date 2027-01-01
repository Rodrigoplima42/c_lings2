// Exercício 30: A tabela que cresce
//
// Quando a tabela fica cheia, as listas ficam longas e a busca, lenta. A saída é
// passar tudo para uma tabela maior. Como o lugar depende do tamanho, ele precisa
// ser calculado de novo.

#include "teste.h"

typedef struct Ficha {
    unsigned numero;
    struct Ficha *proxima;
} Ficha;

static void mudar(Ficha *velha[], unsigned de, Ficha *nova[], unsigned para) {
    for (unsigned i = 0; i < de; i++) {
        while (velha[i] != NULL) {
            Ficha *f = velha[i];
            velha[i] = f->proxima;
            unsigned lugar = i; // TODO: o lugar na tabela nova é outro
            f->proxima = nova[lugar];
            nova[lugar] = f;
        }
    }
}

static bool tem(Ficha *const tabela[], unsigned baldes, unsigned numero) {
    const Ficha *f = tabela[numero % baldes];
    while (f != NULL && f->numero != numero) f = f->proxima;
    return f != NULL;
}

int main(void) {
    Ficha f[] = {{1}, {5}, {9}, {2}};
    Ficha *pequena[4] = {NULL}, *grande[8] = {NULL};
    for (int i = 0; i < 4; i++) {
        f[i].proxima = pequena[f[i].numero % 4];
        pequena[f[i].numero % 4] = &f[i];
    }
    igual(tem(pequena, 4, 5), true);

    mudar(pequena, 4, grande, 8);
    igual(tem(grande, 8, 1), true);
    igual(tem(grande, 8, 5), true);
    igual(tem(grande, 8, 9), true);
    igual(tem(grande, 8, 3), false);
}
