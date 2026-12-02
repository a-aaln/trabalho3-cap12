
#include "huffman.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void testar_frequencias(void)
{
    unsigned int frequencias[NUM_CARACTERES];

    contar_frequencias("ABBA C", frequencias);

    assert(frequencias['A'] == 2);
    assert(frequencias['B'] == 2);
    assert(frequencias['C'] == 1);
    assert(frequencias[' '] == 1);
    assert(frequencias['D'] == 0);
}

void testar_heap(void)
{
    No a = {'A', 5, NULL, NULL};
    No b = {'B', 2, NULL, NULL};
    No c = {'C', 8, NULL, NULL};

    Heap *heap = criar_heap(0);

    assert(heap != NULL);

    inserir_heap(heap, &a);
    inserir_heap(heap, &b);
    inserir_heap(heap, &c);

    assert(remover_minimo(heap) == &b);
    assert(remover_minimo(heap) == &a);
    assert(remover_minimo(heap) == &c);
    assert(remover_minimo(heap) == NULL);

    liberar_heap(heap);
}

void testar_codificacao_decodificacao(void)
{
    No folha_a = {'A', 2, NULL, NULL};
    No folha_b = {'B', 1, NULL, NULL};
    No folha_c = {'C', 2, NULL, NULL};

    No interno = {0, 3, &folha_b, &folha_c};
    No raiz = {0, 5, &folha_a, &interno};

    char codigos[NUM_CARACTERES][MAX_CODIGO];

    gerar_codigos(&raiz, codigos);

    assert(strcmp(codigos['A'], "0") == 0);
    assert(strcmp(codigos['B'], "10") == 0);
    assert(strcmp(codigos['C'], "11") == 0);

    char *codificado = codificar_texto("ABCA", codigos);

    assert(codificado != NULL);
    assert(strcmp(codificado, "010110") == 0);

    assert(calcular_custo_bits("ABCA", codigos) == 6);

    char *decodificado = decodificar_texto(&raiz, codificado);

    assert(decodificado != NULL);
    assert(strcmp(decodificado, "ABCA") == 0);

    free(codificado);
    free(decodificado);
}

void testar_caractere_unico(void)
{
    No raiz = {'X', 3, NULL, NULL};

    char codigos[NUM_CARACTERES][MAX_CODIGO];

    gerar_codigos(&raiz, codigos);

    assert(strcmp(codigos['X'], "0") == 0);

    char *codificado = codificar_texto("XXX", codigos);

    assert(codificado != NULL);
    assert(strcmp(codificado, "000") == 0);

    char *decodificado = decodificar_texto(&raiz, codificado);

    assert(decodificado != NULL);
    assert(strcmp(decodificado, "XXX") == 0);

    free(codificado);
    free(decodificado);
}

void testar_codigos_invalidos(void)
{
    No folha_a = {'A', 2, NULL, NULL};
    No folha_b = {'B', 1, NULL, NULL};
    No folha_c = {'C', 1, NULL, NULL};

    No interno = {0, 2, &folha_b, &folha_c};
    No raiz = {0, 4, &folha_a, &interno};

    char codigos[NUM_CARACTERES][MAX_CODIGO];

    gerar_codigos(&raiz, codigos);

    assert(codificar_texto("Z", codigos) == NULL);
    assert(decodificar_texto(&raiz, "012") == NULL);
    assert(decodificar_texto(&raiz, "1") == NULL);
}

int main(void)
{
    testar_frequencias();
    testar_heap();
    testar_codificacao_decodificacao();
    testar_caractere_unico();
    testar_codigos_invalidos();

    printf("Todos os testes passaram!\n");

    return 0;
}
