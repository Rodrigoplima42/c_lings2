// Exercício 25: Uma saída só
//
// montar pede dois pedaços de memória e pode desistir no meio. Nesse caso, ela
// volta sem devolver o que já tinha pedido. A função já tem um lugar que limpa
// tudo, no fim.

#include "teste.h"

/** Devolve quantas letras os dois textos somam, ou -1 se algum estiver vazio. */
static int medir(const char *a, const char *b) {
    int total = -1;
    char *copia_a = NULL, *copia_b = NULL;

    copia_a = strdup(a);
    if (copia_a == NULL || copia_a[0] == '\0') return -1; // TODO: passe pela limpeza
    copia_b = strdup(b);
    if (copia_b == NULL || copia_b[0] == '\0') goto fim;
    total = (int)(strlen(copia_a) + strlen(copia_b));

fim:
    free(copia_b);
    free(copia_a);
    return total;
}

int main(void) {
    igual(medir("sol", "chuva"), 8);
    igual(medir("sol", ""), -1);
    igual(medir("", "chuva"), -1);
}
