// Exercício 41: O mesmo .h duas vezes
//
// Este exercício tem vários arquivos em um só: cada linha // ===== começa outro,
// e o curso os separa antes de compilar. ponto.h é incluído por forma.h e também
// pelo programa, e o struct acaba definido duas vezes.

// ===== ponto.h =====
// TODO: diga que este arquivo só vale uma vez

typedef struct {
    int x, y;
} Ponto;

// ===== forma.h =====
#pragma once
#include "ponto.h"

typedef struct {
    Ponto canto;
    int lado;
} Quadrado;

// ===== programa.c =====
#include "ponto.h"
#include "forma.h"
#include "teste.h"

int main(void) {
    Ponto p = {1, 2};
    Quadrado q = {p, 10};
    igual(q.canto.x + q.lado, 11);
}
