#include <stdio.h>
#define ASCII_SIZE 256
void contarFrequencias(const char *texto, unsigned freq[ASCII_SIZE]) {
  
    for (int i = 0; i < ASCII_SIZE; i++) {
        freq[i] = 0;
    }
  
    for (int i = 0; texto[i] != '\0'; i++) {
        unsigned char caractere = (unsigned char)texto[i];
        freq[caractere]++;
    }
}

void exibirFrequencias(const unsigned freq[ASCII_SIZE]) {
    printf("Caractere | Frequencia\n");
    printf("----------|-----------\n");
    for (int i = 0; i < ASCII_SIZE; i++) {
        if (freq[i] > 0) {
            if (i == ' ') {
                printf("  'ESP'   |     %u\n", freq[i]);
            } else {
                printf("   '%c'    |     %u\n", i, freq[i]);
            }
        }
    }
}

int main() {
    const char *texto = "ESTRUTURA DE DADOS";
    unsigned frequencias[ASCII_SIZE];

    contarFrequencias(texto, frequencias);
    exibirFrequencias(frequencias);

    return 0;
}
