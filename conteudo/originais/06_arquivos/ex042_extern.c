// Exercício 42: A variável que mora em dois lugares
//
// placar.h é incluído pelos dois .c. Do jeito que está, cada um cria a sua
// variável pontos, e o ligador não sabe qual é a de verdade.

// ===== placar.h =====
#pragma once

int pontos; // TODO: só avise que ela existe; quem cria é o placar.c
void marcar(int quantos);

// ===== placar.c =====
#include "placar.h"

int pontos = 0;

void marcar(int quantos) { pontos += quantos; }

// ===== programa.c =====
#include "placar.h"
#include "teste.h"

int main(void) {
    marcar(3);
    marcar(2);
    igual(pontos, 5);
}
