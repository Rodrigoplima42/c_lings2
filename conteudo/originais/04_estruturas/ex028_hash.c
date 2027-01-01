// Exercício 28: De um texto para um número
//
// Uma tabela hash transforma cada texto em um número, e esse número diz onde
// guardá-lo. O cálculo mistura as letras e estoura de propósito. Só que, em um
// int, estourar não é permitido.

#include "teste.h"

static int misturar(const char *texto) { // TODO: um tipo em que dar a volta é permitido
    int h = 5381;
    for (; *texto != '\0'; texto++) h = h * 33 + (unsigned char)*texto;
    return h;
}

int main(void) {
    igual(misturar(""), 5381);
    igual(misturar("a") == misturar("b"), false);
    igual(misturar("paralelepipedo") == misturar("paralelepipedo"), true);
    igual(misturar("amor") == misturar("roma"), false);
    igual(misturar("paralelepipedo") % 16 < 16, true);
}
