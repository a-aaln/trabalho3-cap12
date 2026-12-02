
#include "huffman.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *obter_texto(int argc, char *argv[])
{
    if (argc > 1) {
        size_t tamanho = 0;

        for (int i = 1; i < argc; i++) {
            tamanho += strlen(argv[i]);

            if (i < argc - 1) {
                tamanho++;
            }
        }

        char *texto = malloc(tamanho + 1);

        if (texto == NULL) {
            return NULL;
        }

        texto[0] = '\0';

        for (int i = 1; i < argc; i++) {
            strcat(texto, argv[i]);

            if (i < argc - 1) {
                strcat(texto, " ");
            }
        }

        return texto;
    }

    char *texto = NULL;
    size_t capacidade = 0;

    printf("Digite o texto: ");
    fflush(stdout);

    if (getline(&texto, &capacidade, stdin) == -1) {
        free(texto);
        return NULL;
    }

    texto[strcspn(texto, "\r\n")] = '\0';

    return texto;
}

int main(int argc, char *argv[])
{
    char *texto = obter_texto(argc, argv);

    if (texto == NULL) {
        fprintf(stderr, "Erro ao ler o texto.\n");
        return EXIT_FAILURE;
    }

    if (texto[0] == '\0') {
        printf("O texto está vazio. Nada para codificar.\n");
        free(texto);
        return EXIT_SUCCESS;
    }

    unsigned int frequencias[NUM_CARACTERES];
    char codigos[NUM_CARACTERES][MAX_CODIGO];

    contar_frequencias(texto, frequencias);

    No *raiz = construir_arvore_huffman(frequencias);

    if (raiz == NULL) {
        fprintf(stderr, "Não foi possível construir a árvore de Huffman.\n");
        free(texto);
        return EXIT_FAILURE;
    }

    gerar_codigos(raiz, codigos);

    char *texto_codificado = codificar_texto(texto, codigos);

    if (texto_codificado == NULL) {
        fprintf(stderr, "Erro ao codificar o texto.\n");
        liberar_arvore(raiz);
        free(texto);
        return EXIT_FAILURE;
    }

    char *texto_decodificado = decodificar_texto(raiz, texto_codificado);

    printf("\nTexto original: %s\n", texto);
    printf("\nFrequências e códigos:\n");

    for (int i = 0; i < NUM_CARACTERES; i++) {
        if (frequencias[i] > 0) {
            if (i == ' ') {
                printf("' ' : %u -> %s\n", frequencias[i], codigos[i]);
            } else if (i == '\n') {
                printf("'\\n': %u -> %s\n", frequencias[i], codigos[i]);
            } else if (i >= 32 && i <= 126) {
                printf("'%c' : %u -> %s\n", i, frequencias[i], codigos[i]);
            } else {
                printf("0x%02X: %u -> %s\n", i, frequencias[i], codigos[i]);
            }
        }
    }

    printf("\nTexto codificado: %s\n", texto_codificado);
    printf("Custo: %zu bits\n", calcular_custo_bits(texto, codigos));

    if (texto_decodificado != NULL) {
        printf("Texto decodificado: %s\n", texto_decodificado);
        printf("Verificação: %s\n",
               strcmp(texto, texto_decodificado) == 0 ? "correta" : "falhou");
    } else {
        printf("Não foi possível decodificar o texto.\n");
    }

    free(texto_decodificado);
    free(texto_codificado);
    liberar_arvore(raiz);
    free(texto);

    return EXIT_SUCCESS;
}
