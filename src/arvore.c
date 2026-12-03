
#include "huffman.h"

#include <limits.h>
#include <stdlib.h>

// Cria um novo nó e inicializa seus filhos como nulos.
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

// Remove e libera todos os nós que ainda estão no heap.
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

// Constrói a árvore a partir das frequências dos caracteres.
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

    // Cada caractere presente recebe um nó inicial.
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

    // Combina os dois nós de menor frequência até formar a árvore.
    while (1) {
        No *esquerda = remover_minimo(heap);

        // Nenhum caractere foi encontrado.
        if (esquerda == NULL) {
            liberar_heap(heap);
            return NULL;
        }

        No *direita = remover_minimo(heap);

        // Se não existe um segundo nó, o primeiro é a raiz da árvore.
        if (direita == NULL) {
            liberar_heap(heap);
            return esquerda;
        }

        // Evita que a soma das frequências ultrapasse o limite do tipo.
        if (esquerda->frequencia > UINT_MAX - direita->frequencia) {
            liberar_arvore(esquerda);
            liberar_arvore(direita);
            liberar_nos_heap(heap);
            return NULL;
        }

        // Cria um nó interno que reúne os dois nós removidos.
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

        // O novo nó volta ao heap para participar das próximas combinações.
        inserir_heap(heap, pai);
    }
}

// Libera todos os nós da árvore, começando pelos filhos.
void liberar_arvore(No *raiz)
{
    if (raiz == NULL) {
        return;
    }

    liberar_arvore(raiz->esquerda);
    liberar_arvore(raiz->direita);

    free(raiz);
}
