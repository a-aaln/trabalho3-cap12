#include <stdlib.h>
#include "huffman.h"

// Estrutura interna do Heap Minimo
struct Heap {
    No **itens;
    size_t tamanho;
    size_t capacidade;
};

// Troca dois nos de posicao
static void trocar(No **a, No **b) {
    No *temp = *a;
    *a = *b;
    *b = temp;
}

// Cria o heap
Heap *criar_heap(size_t capacidade) {
    Heap *heap = malloc(sizeof(Heap));

    if (heap == NULL) {
        return NULL;
    }

    heap->itens = NULL;
    heap->tamanho = 0;
    heap->capacidade = 0;

    if (capacidade > 0) {
        heap->itens = malloc(capacidade * sizeof(No *));

        if (heap->itens == NULL) {
            free(heap);
            return NULL;
        }

        heap->capacidade = capacidade;
    }

    return heap;
}

// Insere um no no heap
void inserir_heap(Heap *heap, No *no) {
    if (heap == NULL || no == NULL) {
        return;
    }

    // Aumenta a capacidade se necessario
    if (heap->tamanho == heap->capacidade) {
        size_t nova_capacidade =
            heap->capacidade == 0 ? 1 : heap->capacidade * 2;

        No **novo = realloc(
            heap->itens,
            nova_capacidade * sizeof(No *)
        );

        if (novo == NULL) {
            return;
        }

        heap->itens = novo;
        heap->capacidade = nova_capacidade;
    }

    // Insere o elemento no final
    size_t i = heap->tamanho;
    heap->itens[i] = no;
    heap->tamanho++;

    // Reorganiza o heap de baixo para cima
    while (i > 0) {
        size_t pai = (i - 1) / 2;

        if (heap->itens[pai]->frequencia <=
            heap->itens[i]->frequencia) {
            break;
        }

        trocar(&heap->itens[pai], &heap->itens[i]);

        i = pai;
    }
}

// Remove e retorna o no de menor frequencia
No *remover_minimo(Heap *heap) {
    if (heap == NULL || heap->tamanho == 0) {
        return NULL;
    }

    // Guarda o menor elemento, que esta na raiz
    No *menor = heap->itens[0];

    heap->tamanho--;

    if (heap->tamanho == 0) {
        return menor;
    }

    // Coloca o ultimo elemento na raiz
    heap->itens[0] = heap->itens[heap->tamanho];

    size_t i = 0;

    // Reorganiza o heap de cima para baixo
    while (1) {
        size_t esquerda = 2 * i + 1;
        size_t direita = 2 * i + 2;
        size_t menor_indice = i;

        if (esquerda < heap->tamanho &&
            heap->itens[esquerda]->frequencia <
            heap->itens[menor_indice]->frequencia) {
            menor_indice = esquerda;
        }

        if (direita < heap->tamanho &&
            heap->itens[direita]->frequencia <
            heap->itens[menor_indice]->frequencia) {
            menor_indice = direita;
        }

        if (menor_indice == i) {
            break;
        }

        trocar(&heap->itens[i],
               &heap->itens[menor_indice]);

        i = menor_indice;
    }

    return menor;
}

// Libera a memoria do heap
void liberar_heap(Heap *heap) {
    if (heap == NULL) {
        return;
    }

    free(heap->itens);
    free(heap);
}