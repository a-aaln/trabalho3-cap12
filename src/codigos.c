
#include "huffman.h"

#include <stdlib.h>
#include <string.h>

// Percorre a árvore e guarda o caminho percorrido até cada folha.
static void percorrer_arvore(
    const No *no,
    char caminho[MAX_CODIGO],
    size_t profundidade,
    char codigos[NUM_CARACTERES][MAX_CODIGO])
{
    if (no == NULL) {
        return;
    }

    // Uma folha representa um caractere e seu código correspondente.
    if (no->esquerda == NULL && no->direita == NULL) {
        // Caso especial: árvore com apenas um caractere.
        if (profundidade == 0) {
            codigos[no->caractere][0] = '0';
            codigos[no->caractere][1] = '\0';
        } else {
            caminho[profundidade] = '\0';
            strcpy(codigos[no->caractere], caminho);
        }
        return;
    }

    // O caminho para a esquerda recebe o bit 0.
    if (no->esquerda != NULL) {
        caminho[profundidade] = '0';
        percorrer_arvore(no->esquerda, caminho,
                         profundidade + 1, codigos);
    }

    // O caminho para a direita recebe o bit 1.
    if (no->direita != NULL) {
        caminho[profundidade] = '1';
        percorrer_arvore(no->direita, caminho,
                         profundidade + 1, codigos);
    }
}

// Prepara a tabela de códigos e inicia o percurso da árvore.
void gerar_codigos(const No *raiz,
                   char codigos[NUM_CARACTERES][MAX_CODIGO])
{
    char caminho[MAX_CODIGO];

    // Uma posição vazia indica que o caractere não possui código.
    for (int i = 0; i < NUM_CARACTERES; i++) {
        codigos[i][0] = '\0';
    }

    percorrer_arvore(raiz, caminho, 0, codigos);
}

// Substitui cada caractere do texto pelo seu código binário.
char *codificar_texto(
    const char *texto,
    const char codigos[NUM_CARACTERES][MAX_CODIGO])
{
    if (texto == NULL) {
        return NULL;
    }

    size_t tamanho = 0;

    // Calcula antecipadamente o espaço necessário para o resultado.
    for (size_t i = 0; texto[i] != '\0'; i++) {
        const char *codigo = codigos[(unsigned char)texto[i]];

        if (codigo[0] == '\0') {
            return NULL;
        }

        tamanho += strlen(codigo);
    }

    char *resultado = malloc(tamanho + 1);

    if (resultado == NULL) {
        return NULL;
    }

    size_t posicao = 0;

    // Copia os códigos para formar a sequência binária final.
    for (size_t i = 0; texto[i] != '\0'; i++) {
        const char *codigo = codigos[(unsigned char)texto[i]];
        size_t tamanho_codigo = strlen(codigo);

        memcpy(resultado + posicao, codigo, tamanho_codigo);
        posicao += tamanho_codigo;
    }

    resultado[posicao] = '\0';

    return resultado;
}

// Soma o tamanho dos códigos utilizados pelo texto.
size_t calcular_custo_bits(
    const char *texto,
    const char codigos[NUM_CARACTERES][MAX_CODIGO])
{
    if (texto == NULL) {
        return 0;
    }

    size_t custo = 0;

    for (size_t i = 0; texto[i] != '\0'; i++) {
        const char *codigo = codigos[(unsigned char)texto[i]];

        if (codigo[0] == '\0') {
            return 0;
        }

        custo += strlen(codigo);
    }

    return custo;
}
