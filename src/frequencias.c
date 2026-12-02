
#include "huffman.h"

void contar_frequencias(
    const char *texto,
    unsigned int frequencias[NUM_CARACTERES])
{
    if (texto == NULL || frequencias == NULL) {
        return;
    }

    for (int i = 0; i < NUM_CARACTERES; i++) {
        frequencias[i] = 0;
    }

    for (size_t i = 0; texto[i] != '\0'; i++) {
        unsigned char caractere = (unsigned char)texto[i];
        frequencias[caractere]++;
    }
}
