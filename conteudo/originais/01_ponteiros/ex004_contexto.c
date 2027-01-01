// Exercício 4: A mochila da função
//
// para_cada chama uma função para cada número. Como a função precisa de algo a
// mais, como um total, ela recebe também um ponteiro genérico, void *, que
// para_cada só repassa. Em acumular, falta abrir essa mochila.

#include "teste.h"

typedef void Acao(int numero, void *contexto);

static void para_cada(const int *numeros, int quantos, Acao *acao, void *contexto) {
    for (int i = 0; i < quantos; i++) acao(numeros[i], contexto);
}

static void acumular(int numero, void *contexto) {
    *contexto += numero; // TODO: diga que tipo está guardado aqui
}

int main(void) {
    int total = 0;
    para_cada((int[]){5, 10, 20}, 3, acumular, &total);
    igual(total, 35);

    int outro = 100;
    para_cada((int[]){1, 2}, 2, acumular, &outro);
    igual(outro, 103);
}
