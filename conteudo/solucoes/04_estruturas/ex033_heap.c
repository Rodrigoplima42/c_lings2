// Exercício 33: O menor sempre na frente
//
// Um heap mantém o menor valor na posição 0. Quando ele sai, o último ocupa o
// lugar e desce, trocando com o menor dos dois filhos. Aqui ele troca sempre com
// o da esquerda.

#include "teste.h"

static int tirar(int *heap, int *quantos) {
    int menor = heap[0];
    heap[0] = heap[--*quantos];
    for (int i = 0; 2 * i + 1 < *quantos;) {
        int esquerda = 2 * i + 1, direita = esquerda + 1;
        int filho = direita < *quantos && heap[direita] < heap[esquerda] ? direita : esquerda;
        if (heap[i] <= heap[filho]) break;
        int guardado = heap[i];
        heap[i] = heap[filho];
        heap[filho] = guardado;
        i = filho;
    }
    return menor;
}

int main(void) {
    int heap[] = {1, 5, 2, 9, 6, 3, 4};
    int quantos = 7;
    igual(tirar(heap, &quantos), 1);
    igual(tirar(heap, &quantos), 2);
    igual(tirar(heap, &quantos), 3);
    igual(tirar(heap, &quantos), 4);
    igual(tirar(heap, &quantos), 5);
    igual(quantos, 2);
}
