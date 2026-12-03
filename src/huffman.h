
#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <stddef.h>

#define NUM_CARACTERES 256
#define MAX_CODIGO NUM_CARACTERES

// Representa um nó da árvore de Huffman.
typedef struct No {
    unsigned char caractere;
    unsigned int frequencia;
    struct No *esquerda;
    struct No *direita;
} No;

// O conteúdo do heap é definido internamente em heap.c.
typedef struct Heap Heap;

/* Funções de frequencias.c */

// Conta quantas vezes cada caractere aparece no texto.
void contar_frequencias(const char *texto,
                        unsigned int frequencias[NUM_CARACTERES]);

/* Funções de heap.c */

// Cria, utiliza e libera a fila de prioridades.
Heap *criar_heap(size_t capacidade);
void inserir_heap(Heap *heap, No *no);
No *remover_minimo(Heap *heap);
void liberar_heap(Heap *heap);

/* Funções de arvore.c */

// Cria nós, constrói a árvore de Huffman e libera sua memória.
No *criar_no(unsigned char caractere, unsigned int frequencia);
No *construir_arvore_huffman(
    const unsigned int frequencias[NUM_CARACTERES]);
void liberar_arvore(No *raiz);

/* Funções de codigos.c */

// Gera os códigos binários e realiza a codificação do texto.
void gerar_codigos(const No *raiz,
                   char codigos[NUM_CARACTERES][MAX_CODIGO]);

char *codificar_texto(
    const char *texto,
    const char codigos[NUM_CARACTERES][MAX_CODIGO]);

// Calcula a quantidade total de bits utilizada na codificação.
size_t calcular_custo_bits(
    const char *texto,
    const char codigos[NUM_CARACTERES][MAX_CODIGO]);

/* Funções de decodificacao.c */

// Recupera o texto original percorrendo a árvore com os bits recebidos.
char *decodificar_texto(const No *raiz, const char *texto_codificado);

#endif
