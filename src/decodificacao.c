
#include "huffman.h"

#include <stdlib.h>

char *decodificar_texto(const No *raiz, const char *texto_codificado)
{
    if (raiz == NULL || texto_codificado == NULL) {
        return NULL;
    }

    size_t tamanho = 0;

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

    for (size_t i = 0; i < tamanho; i++) {
        if (texto_codificado[i] == '0') {
            atual = atual->esquerda;
        } else {
            atual = atual->direita;
        }

        if (atual == NULL) {
            free(resultado);
            return NULL;
        }

        if (atual->esquerda == NULL && atual->direita == NULL) {
            resultado[posicao++] = atual->caractere;
            atual = raiz;
        }
    }

    if (atual != raiz) {
        free(resultado);
        return NULL;
    }

    resultado[posicao] = '\0';

    return resultado;
}
