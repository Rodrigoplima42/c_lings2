// Exercício 7: Uma matriz não é int **
//
// somar recebe uma matriz de três colunas. O parâmetro diz int **, um ponteiro
// para ponteiros, mas dentro de uma matriz não há nenhum ponteiro: só os
// números, em fila.

#include "teste.h"

static int somar(int **matriz, int linhas) { // TODO: um ponteiro para linhas de 3 int
    int total = 0;
    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < 3; j++) total += matriz[i][j];
    }
    return total;
}

int main(void) {
    int tabela[2][3] = {{1, 2, 3}, {4, 5, 6}};
    igual(somar(tabela, 2), 21);
    igual(somar(tabela, 1), 6);
}
