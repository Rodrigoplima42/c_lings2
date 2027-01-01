// Exercício 45: A função que mora no .h
//
// dobro é pequena e fica no .h, para o compilador poder colá-la em cada lugar.
// Com inline sozinho, o C promete que há uma versão comum dela em algum .c, e não
// há.
//
// Opções do gcc: -fno-inline

// ===== contas.h =====
#pragma once

inline int dobro(int n) { return n * 2; } // TODO: uma palavra a mais resolve

// ===== area.c =====
#include "contas.h"

int perimetro(int largura, int altura) { return dobro(largura + altura); }

// ===== programa.c =====
#include "contas.h"
#include "teste.h"

int perimetro(int largura, int altura);

int main(void) {
    igual(dobro(21), 42);
    igual(perimetro(3, 4), 14);
}
