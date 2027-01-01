// Exercício 3: Funções dentro de um array
//
// Uma calculadora pode escolher a conta com um switch, ou guardar as funções em
// um array e usar a posição. Falta declarar esse array direito: do jeito que
// está, ele não é de ponteiros para função.

#include "teste.h"

static double somar(double a, double b) { return a + b; }
static double subtrair(double a, double b) { return a - b; }
static double multiplicar(double a, double b) { return a * b; }

static double calcular(char operador, double a, double b) {
    static const char operadores[] = "+-*";
    static double *contas[](double, double) = {somar, subtrair, multiplicar}; // TODO: faltam ( )
    const char *achado = strchr(operadores, operador);
    return contas[achado - operadores](a, b);
}

int main(void) {
    igual(calcular('+', 2, 3), 5);
    igual(calcular('-', 2, 3), -1);
    igual(calcular('*', 2, 3), 6);
}
