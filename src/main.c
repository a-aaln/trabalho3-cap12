
#include "huffman.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Obtém o texto pelos argumentos ou pela entrada do usuário.
static char *obter_texto(int argc, char *argv[])
{
    if (argc > 1) {
        size_t tamanho = 0;

        // Calcula o tamanho considerando os espaços entre os argumentos.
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

        // Junta os argumentos em uma única sequência de texto.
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

    // Remove a quebra de linha adicionada pela entrada.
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

    // Etapa 1: conta as ocorrências de cada caractere.
    contar_frequencias(texto, frequencias);

    // Etapa 2: constrói a árvore com base nas frequências.
    No *raiz = construir_arvore_huffman(frequencias);

    if (raiz == NULL) {
        fprintf(stderr, "Não foi possível construir a árvore de Huffman.\n");
        free(texto);
        return EXIT_FAILURE;
    }

    // Etapa 3: gera os códigos binários a partir da árvore.
    gerar_codigos(raiz, codigos);

    // Etapa 4: substitui os caracteres pelos códigos correspondentes.
    char *texto_codificado = codificar_texto(texto, codigos);

    if (texto_codificado == NULL) {
        fprintf(stderr, "Erro ao codificar o texto.\n");
        liberar_arvore(raiz);
        free(texto);
        return EXIT_FAILURE;
    }

    // Etapa 5: tenta recuperar o texto original.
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

    int resultado = EXIT_SUCCESS;

    // Compara o texto recuperado com o texto original.
    if (texto_decodificado != NULL &&
        strcmp(texto, texto_decodificado) == 0) {
        printf("Texto decodificado: %s\n", texto_decodificado);
        printf("Verificação: correta\n");
    } else {
        printf("Não foi possível recuperar corretamente o texto original.\n");
        resultado = EXIT_FAILURE;
    }

    // Libera a memória alocada durante a execução.
    free(texto_decodificado);
    free(texto_codificado);
    liberar_arvore(raiz);
    free(texto);

    return resultado;
}
