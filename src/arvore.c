

#include "huffman.h"

#include <limits.h>
#include <stdlib.h>

// Cria um novo nó da árvore
No *criar_no(unsigned char caractere, unsigned int frequencia)
{
    No *novo = malloc(sizeof(No));

    if (novo == NULL) {
        return NULL;
    }

    novo->caractere = caractere;
    novo->frequencia = frequencia;
    novo->esquerda = NULL;
    novo->direita = NULL;

    return novo;
}

// Libera todos os nós que ainda estão no heap
static void liberar_nos_heap(Heap *heap)
{
    if (heap == NULL) {
        return;
    }

    No *no;

    while ((no = remover_minimo(heap)) != NULL) {
        liberar_arvore(no);
    }

    liberar_heap(heap);
}

// Constrói a árvore de Huffman
No *construir_arvore_huffman(
    const unsigned int frequencias[NUM_CARACTERES])
{
    if (frequencias == NULL) {
        return NULL;
    }

    Heap *heap = criar_heap(NUM_CARACTERES);

    if (heap == NULL) {
        return NULL;
    }

    // Cria um nó para cada caractere existente
    for (int i = 0; i < NUM_CARACTERES; i++) {
        if (frequencias[i] > 0) {
            No *novo = criar_no(
                (unsigned char)i,
                frequencias[i]
            );

            if (novo == NULL) {
                liberar_nos_heap(heap);
                return NULL;
            }

            inserir_heap(heap, novo);
        }
    }

    // Combina os dois nós de menor frequência
    while (1) {
        No *esquerda = remover_minimo(heap);

        // Nenhum caractere foi encontrado
        if (esquerda == NULL) {
            liberar_heap(heap);
            return NULL;
        }

        No *direita = remover_minimo(heap);

        // Restou apenas um nó: ele será a raiz
        if (direita == NULL) {
            liberar_heap(heap);
            return esquerda;
        }

        // Verifica se a soma das frequências ultrapassa o limite
        if (esquerda->frequencia > UINT_MAX - direita->frequencia) {
            liberar_arvore(esquerda);
            liberar_arvore(direita);
            liberar_nos_heap(heap);
            return NULL;
        }

        // Cria o nó pai
        No *pai = criar_no(
            '\0',
            esquerda->frequencia + direita->frequencia
        );

        if (pai == NULL) {
            liberar_arvore(esquerda);
            liberar_arvore(direita);
            liberar_nos_heap(heap);
            return NULL;
        }

        pai->esquerda = esquerda;
        pai->direita = direita;

        inserir_heap(heap, pai);
    }
}

// Libera a árvore recursivamente
void liberar_arvore(No *raiz)
{
    if (raiz == NULL) {
        return;
    }

    liberar_arvore(raiz->esquerda);
    liberar_arvore(raiz->direita);

    free(raiz);
}
