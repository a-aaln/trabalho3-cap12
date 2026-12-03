
#include "huffman.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Verifica se a contagem de ocorrências dos caracteres está correta.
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

// Verifica se o heap remove primeiro o nó de menor frequência.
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

// Verifica a geração dos códigos e a recuperação do texto original.
void testar_codificacao_decodificacao(void)
{
    // Monta manualmente uma árvore para testar os módulos separadamente.
    No folha_a = {'A', 2, NULL, NULL};
    No folha_b = {'B', 1, NULL, NULL};
    No folha_c = {'C', 2, NULL, NULL};

    No interno = {0, 3, &folha_b, &folha_c};
    No raiz = {0, 5, &folha_a, &interno};

    char codigos[NUM_CARACTERES][MAX_CODIGO];

    gerar_codigos(&raiz, codigos);

    // Confere se cada caractere recebeu o código esperado.
    assert(strcmp(codigos['A'], "0") == 0);
    assert(strcmp(codigos['B'], "10") == 0);
    assert(strcmp(codigos['C'], "11") == 0);

    char *codificado = codificar_texto("ABCA", codigos);

    assert(codificado != NULL);
    assert(strcmp(codificado, "010110") == 0);

    // Confere a quantidade total de bits utilizada.
    assert(calcular_custo_bits("ABCA", codigos) == 6);

    char *decodificado = decodificar_texto(&raiz, codificado);

    assert(decodificado != NULL);
    assert(strcmp(decodificado, "ABCA") == 0);

    free(codificado);
    free(decodificado);
}

// Verifica o comportamento quando o texto possui apenas um caractere distinto.
void testar_caractere_unico(void)
{
    No raiz = {'X', 3, NULL, NULL};

    char codigos[NUM_CARACTERES][MAX_CODIGO];

    gerar_codigos(&raiz, codigos);

    // Nesse caso especial, o caractere recebe o código 0.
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

// Verifica se entradas inválidas são rejeitadas pelas funções.
void testar_codigos_invalidos(void)
{
    No folha_a = {'A', 2, NULL, NULL};
    No folha_b = {'B', 1, NULL, NULL};
    No folha_c = {'C', 1, NULL, NULL};

    No interno = {0, 2, &folha_b, &folha_c};
    No raiz = {0, 4, &folha_a, &interno};

    char codigos[NUM_CARACTERES][MAX_CODIGO];

    gerar_codigos(&raiz, codigos);

    // Testa um caractere sem código e duas sequências binárias inválidas.
    assert(codificar_texto("Z", codigos) == NULL);
    assert(decodificar_texto(&raiz, "012") == NULL);
    assert(decodificar_texto(&raiz, "1") == NULL);
}

// Verifica a construção automática da árvore a partir das frequências.
void testar_construcao_arvore(void)
{
    unsigned int frequencias[NUM_CARACTERES];

    contar_frequencias("AAABBCC", frequencias);

    // Constrói a árvore utilizando as frequências calculadas.
    No *raiz = construir_arvore_huffman(frequencias);

    assert(raiz != NULL);
    assert(raiz->frequencia == 7);

    // Confere se os caracteres estão presentes na árvore.
    char codigos[NUM_CARACTERES][MAX_CODIGO];

    gerar_codigos(raiz, codigos);

    assert(codigos['A'][0] != '\0');
    assert(codigos['B'][0] != '\0');
    assert(codigos['C'][0] != '\0');

    // Verifica se o texto pode ser codificado e recuperado.
    char *codificado = codificar_texto("AAABBCC", codigos);
    assert(codificado != NULL);

    char *decodificado = decodificar_texto(raiz, codificado);

    assert(decodificado != NULL);
    assert(strcmp(decodificado, "AAABBCC") == 0);

    // Libera a memória utilizada durante o teste.
    free(codificado);
    free(decodificado);
    liberar_arvore(raiz);
}

int main(void)
{
    // Executa todos os testes na sequência.
    testar_frequencias();
    testar_heap();
    testar_codificacao_decodificacao();
    testar_caractere_unico();
    testar_codigos_invalidos();
    testar_construcao_arvore();

    printf("Todos os testes passaram!\n");

    return 0;
}
