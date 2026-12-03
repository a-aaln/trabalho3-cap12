
#include "huffman.h"

// Conta a quantidade de ocorrências de cada caractere no texto.
void contar_frequencias(
    const char *texto,
    unsigned int frequencias[NUM_CARACTERES])
{
    if (texto == NULL || frequencias == NULL) {
        return;
    }

    // Inicializa todas as frequências com zero.
    for (int i = 0; i < NUM_CARACTERES; i++) {
        frequencias[i] = 0;
    }

    // Percorre o texto e incrementa a posição correspondente a cada byte.
    for (size_t i = 0; texto[i] != '\0'; i++) {
        unsigned char caractere = (unsigned char)texto[i];
        frequencias[caractere]++;
    }
}
