
#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stddef.h>

#define NUM_CARACTERES 256
#define MAX_CODIGO NUM_CARACTERES

typedef struct No {
    unsigned char caractere;
    unsigned int frequencia;
    struct No *esquerda;
    struct No *direita;
} No;

typedef struct Heap Heap;

/* frequencias.c */
void contar_frequencias(const char *texto,
                        unsigned int frequencias[NUM_CARACTERES]);

/* heap.c */
Heap *criar_heap(size_t capacidade);
void inserir_heap(Heap *heap, No *no);
No *remover_minimo(Heap *heap);
void liberar_heap(Heap *heap);

/* arvore.c */
No *criar_no(unsigned char caractere, unsigned int frequencia);
No *construir_arvore_huffman(
    const unsigned int frequencias[NUM_CARACTERES]);
void liberar_arvore(No *raiz);

/* codigos.c */
void gerar_codigos(const No *raiz,
                   char codigos[NUM_CARACTERES][MAX_CODIGO]);

char *codificar_texto(
    const char *texto,
    const char codigos[NUM_CARACTERES][MAX_CODIGO]);

size_t calcular_custo_bits(
    const char *texto,
    const char codigos[NUM_CARACTERES][MAX_CODIGO]);

/* decodificacao.c */
char *decodificar_texto(const No *raiz, const char *texto_codificado);

#endif
