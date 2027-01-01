// Exercício 38: Escolher a função pelo tipo
//
// DESCREVER chama uma função diferente para cada tipo de valor. Ela funciona com
// int e com texto, mas ninguém previu o double.

#include "teste.h"

static char texto[64];

static const char *de_int(int n) {
    snprintf(texto, sizeof texto, "inteiro %d", n);
    return texto;
}

static const char *de_double(double n) {
    snprintf(texto, sizeof texto, "real %.1f", n);
    return texto;
}

static const char *de_texto(const char *t) {
    snprintf(texto, sizeof texto, "texto \"%s\"", t);
    return texto;
}

#define DESCREVER(x) _Generic((x), \
    int: de_int,                   \
    double: de_double,             \
    char *: de_texto)(x) // TODO: falta um tipo nesta lista

int main(void) {
    igual(DESCREVER(42), "inteiro 42");
    igual(DESCREVER("oi"), "texto \"oi\"");
    igual(DESCREVER(2.5), "real 2.5");
}
