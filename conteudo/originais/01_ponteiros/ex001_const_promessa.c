// Exercício 1: A promessa de só ler
//
// contar diz quantas vezes uma letra aparece em um texto. Ela só lê, mas não
// avisa isso a ninguém: quem tem um texto const não consegue usá-la.

#include "teste.h"

static int contar(char *texto, char letra) { // TODO: prometa que o texto não será mudado
    int total = 0;
    for (; *texto != '\0'; texto++) {
        if (*texto == letra) total++;
    }
    return total;
}

int main(void) {
    const char *frase = "a arara amarela";
    igual(contar(frase, 'a'), 7);
    igual(contar(frase, 'z'), 0);
}
