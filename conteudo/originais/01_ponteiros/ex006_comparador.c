// Exercício 6: O comparador recebe o endereço
//
// qsort ordena qualquer array, e chama uma função sua para comparar. Ela recebe
// o endereço de dois itens. Aqui cada item já é um ponteiro, para um texto, e a
// função se confundiu de andar.

#include "teste.h"

static int comparar(const void *a, const void *b) {
    const char *x = a, *y = b; // TODO: isto é o endereço do item, e não o item
    return strcmp(x, y);
}

int main(void) {
    const char *frutas[] = {"uva", "caju", "manga", "amora"};
    qsort(frutas, 4, sizeof frutas[0], comparar);
    igual(frutas[0], "amora");
    igual(frutas[1], "caju");
    igual(frutas[2], "manga");
    igual(frutas[3], "uva");
}
