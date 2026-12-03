
#include "huffman.h"

#include <stdlib.h>

// Recupera o texto original percorrendo a árvore com os bits recebidos.
char *decodificar_texto(const No *raiz, const char *texto_codificado)
{
    if (raiz == NULL || texto_codificado == NULL) {
        return NULL;
    }

    size_t tamanho = 0;

    // Verifica se a sequência contém apenas os bits 0 e 1.
    for (size_t i = 0; texto_codificado[i] != '\0'; i++) {
        if (texto_codificado[i] != '0' &&
            texto_codificado[i] != '1') {
            return NULL;
        }

        tamanho++;
    }

    char *resultado = malloc(tamanho + 1);

    if (resultado == NULL) {
        return NULL;
    }

    // Em uma árvore com uma única folha, o código utilizado é sempre 0.
    if (raiz->esquerda == NULL && raiz->direita == NULL) {
        for (size_t i = 0; i < tamanho; i++) {
            if (texto_codificado[i] != '0') {
                free(resultado);
                return NULL;
            }

            resultado[i] = raiz->caractere;
        }

        resultado[tamanho] = '\0';
        return resultado;
    }

    const No *atual = raiz;
    size_t posicao = 0;

    // Cada bit determina qual caminho deve ser seguido na árvore.
    for (size_t i = 0; i < tamanho; i++) {
        if (texto_codificado[i] == '0') {
            atual = atual->esquerda;
        } else {
            atual = atual->direita;
        }

        // Um caminho inexistente indica uma sequência inválida.
        if (atual == NULL) {
            free(resultado);
            return NULL;
        }

        // Ao chegar a uma folha, recupera o caractere e volta à raiz.
        if (atual->esquerda == NULL && atual->direita == NULL) {
            resultado[posicao++] = atual->caractere;
            atual = raiz;
        }
    }

    // Se o percurso não terminou na raiz, o último código está incompleto.
    if (atual != raiz) {
        free(resultado);
        return NULL;
    }

    resultado[posicao] = '\0';

    return resultado;
}
