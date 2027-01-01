// Exercício 34: Do elo para a pessoa
//
// Aqui o elo da lista fica dentro da própria pessoa. A lista só conhece elos.
// Para voltar do elo à pessoa, é preciso recuar na memória até o começo do
// struct.

#include <stddef.h>
#include "teste.h"

typedef struct Elo {
    struct Elo *proximo;
} Elo;

typedef struct {
    int idade;
    const char *nome;
    Elo elo;
} Pessoa;

static Pessoa *dono(Elo *elo) {
    return (Pessoa *)elo; // TODO: o elo não fica no começo da pessoa
}

int main(void) {
    Pessoa beto = {.idade = 41, .nome = "Beto"};
    Pessoa ana = {.idade = 30, .nome = "Ana", .elo = {&beto.elo}};

    Elo *lista = &ana.elo;
    igual(dono(lista) == &ana, true);
    igual(dono(lista)->nome, "Ana");
    igual(dono(lista->proximo)->nome, "Beto");

    int soma = 0;
    for (Elo *e = lista; e != NULL; e = e->proximo) soma += dono(e)->idade;
    igual(soma, 71);
}
