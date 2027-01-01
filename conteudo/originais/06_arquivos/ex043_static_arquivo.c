// Exercício 43: Um nome só deste arquivo
//
// Os dois módulos têm uma função de ajuda chamada preparar. Cada uma só interessa
// ao próprio arquivo, mas as duas estão visíveis para o programa todo, e se
// chocam.

// ===== som.c =====
static int volume = 0;

static void preparar(void) { volume = 7; }

int ligar_som(void) {
    preparar();
    return volume;
}

// ===== tela.c =====
static int brilho = 0;

int preparar(void) { return brilho = 50; } // TODO: esconda esta função dos outros arquivos

int ligar_tela(void) { return preparar(); }

// ===== programa.c =====
#include "teste.h"

int ligar_som(void);
int ligar_tela(void);
int preparar(void) { return 1; } // a do programa: esta pode ser vista por todos

int main(void) {
    igual(preparar(), 1);
    igual(ligar_som(), 7);
    igual(ligar_tela(), 50);
}
