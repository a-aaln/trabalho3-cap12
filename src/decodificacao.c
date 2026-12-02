#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    unsigned char caractere;
    unsigned freq;
    struct No *esq;
    struct No *dir;
} No;

void decodificarTexto(No *raiz, const char *textoCodificado, char *textoDecodificado) {
    if (raiz == NULL) {
        textoDecodificado[0] = '\0';
        return;
    }

    No *atual = raiz;
    int pos = 0;

    if (raiz->esq == NULL && raiz->dir == NULL) {
        for (int i = 0; textoCodificado[i] != '\0'; i++) {
            textoDecodificado[pos++] = raiz->caractere;
        }
        textoDecodificado[pos] = '\0';
        return;
    }
  
    for (int i = 0; textoCodificado[i] != '\0'; i++) {
        if (textoCodificado[i] == '0') {
            atual = atual->esq; 
        } else if (textoCodificado[i] == '1') {
            atual = atual->dir; 
        }

        if (atual->esq == NULL && atual->dir == NULL) {
            textoDecodificado[pos++] = atual->caractere;
            atual = raiz; 
        }
    }
    textoDecodificado[pos] = '\0'; 
}
