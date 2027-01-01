// Exercício 44: O struct que ninguém vê por dentro
//
// conta.h só diz que Conta existe, sem mostrar os campos. Assim, ninguém de fora
// mexe no saldo por engano. O programa tentou ler o campo direto. Há uma função
// para isso.

// ===== conta.h =====
#pragma once

typedef struct Conta Conta; // os campos só aparecem em conta.c

Conta *conta_abrir(void);
void conta_depositar(Conta *conta, int valor);
int conta_saldo(const Conta *conta);
void conta_fechar(Conta *conta);

// ===== conta.c =====
#include <stdlib.h>
#include "conta.h"

struct Conta {
    int saldo;
};

Conta *conta_abrir(void) { return calloc(1, sizeof(Conta)); }
void conta_depositar(Conta *conta, int valor) {
    if (valor > 0) conta->saldo += valor;
}
int conta_saldo(const Conta *conta) { return conta->saldo; }
void conta_fechar(Conta *conta) { free(conta); }

// ===== programa.c =====
#include "conta.h"
#include "teste.h"

int main(void) {
    Conta *ana = conta_abrir();
    conta_depositar(ana, 100);
    conta_depositar(ana, -999);
    int saldo = ana->saldo; // TODO: peça o saldo a quem conhece a conta
    conta_fechar(ana);
    igual(saldo, 100);
}
