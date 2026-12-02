# Algoritmo de Huffman

Trabalho de Estrutura de Dados I (UESPI): Capítulo 12 — Processamento de Cadeias.

Este trabalho implementa o algoritmo de Huffman em linguagem C, uma técnica de compressão de dados que utiliza códigos binários de tamanhos variáveis para representar caracteres.

Sua principal característica é atribuir códigos menores aos caracteres que aparecem com maior frequência e códigos maiores aos que aparecem menos vezes. Dessa maneira, é possível reduzir a quantidade de bits necessária para representar um texto.

## 1. Como compilar e executar

O algoritmo utiliza `gcc` e `make` para compilação e execução.

```bash
make                          # Compila o programa
./huffman                     # Executa e solicita um texto
./huffman "seu texto aqui"    # Executa com um texto como argumento
make test                     # Executa os testes automatizados
make clean                    # Remove os executáveis
```

## 2. Funcionamento do algoritmo

### 2.1. Contagem de frequências

Inicialmente, o programa percorre o texto e contabiliza quantas vezes cada caractere aparece.

Essas informações são armazenadas em um vetor de frequências, no qual cada posição representa um possível valor de byte.

O módulo responsável por essa etapa é `frequencias.c`.

### 2.2. Min-heap

O min-heap funciona como uma fila de prioridades, permitindo acessar rapidamente o nó que possui a menor frequência.

Na implementação do algoritmo, os nós são organizados de acordo com o campo `frequencia`.

O módulo responsável por essa estrutura é `heap.c`.

### 2.3. Construção da árvore de Huffman

A construção da árvore utiliza as frequências dos caracteres e o min-heap.

O processo consiste em:

1. Criar um nó para cada caractere existente no texto.
2. Inserir os nós no min-heap.
3. Remover os dois nós de menor frequência.
4. Criar um novo nó que reúna os dois anteriores.
5. Definir a frequência do novo nó como a soma das frequências dos seus filhos.
6. Inserir o novo nó novamente no heap.
7. Repetir o processo até restar apenas um nó.

O nó restante representa a raiz da árvore de Huffman.

### 2.4. Geração dos códigos

Depois da construção da árvore, o programa percorre seus nós para determinar o código binário de cada caractere.

A regra utilizada é:

- Caminho para a esquerda: bit 0.
- Caminho para a direita: bit 1.

Ao alcançar uma folha, o caminho percorrido representa o código daquele caractere.

Essa etapa é implementada em `codigos.c`.

### 2.5. Codificação

Com os códigos disponíveis, o programa percorre o texto original e substitui cada caractere pelo seu respectivo código binário.

O resultado é uma sequência de caracteres '0' e '1'.

O módulo `codigos.c` também calcula o custo da codificação, somando o tamanho dos códigos utilizados.

### 2.6. Decodificação

A decodificação percorre a árvore utilizando os bits da sequência codificada.

- O bit 0 direciona o percurso para a esquerda.
- O bit 1 direciona o percurso para a direita.
- Ao alcançar uma folha, o caractere correspondente é recuperado.
- Após recuperar o caractere, o percurso recomeça na raiz.

Essa etapa é implementada em `decodificacao.c`.

## 3. Organização do trabalho

| Arquivo ou diretório | Responsabilidade |
|---|---|
| `src/huffman.h` | Estruturas, constantes e protótipos |
| `src/main.c` | Fluxo principal do programa |
| `src/frequencias.c` | Contagem das frequências |
| `src/heap.c` | Implementação do min-heap |
| `src/arvore.c` | Construção e liberação da árvore |
| `src/codigos.c` | Geração dos códigos, codificação e cálculo do custo |
| `src/decodificacao.c` | Recuperação do texto original |
| `tests/testes.c` | Implementação dos testes automatizados |
| `tests/casos/` | Arquivos com exemplos de entrada para os testes |
| `Makefile` | Comandos de compilação, testes e limpeza |

## 4. Verificação da implementação

A verificação da implementação consiste em comparar o texto original com o texto recuperado após a decodificação.

Quando ambos são iguais, significa que o processo de codificação e decodificação preservou o conteúdo do texto.

## 5. Testes automatizados

Para verificar o funcionamento dos módulos implementados, foram desenvolvidos testes automatizados em `tests/testes.c`.

Os testes utilizam a biblioteca `assert.h` para comparar os resultados obtidos com os resultados esperados. Caso alguma condição não seja atendida, o teste é interrompido e uma falha é indicada.

Foram realizados testes para as seguintes funcionalidades:

- **Contagem de frequências:** verifica se os caracteres são contabilizados corretamente.
- **Min-heap:** verifica se os nós são organizados de acordo com suas frequências e removidos na ordem correta.
- **Codificação:** verifica se os caracteres são convertidos nos códigos binários esperados.
- **Decodificação:** verifica se a sequência binária recupera corretamente o texto original.
- **Casos especiais:** verifica situações como textos com um único caractere, caracteres sem código correspondente e sequências binárias inválidas.

Também foram criados arquivos de entrada em `tests/casos/`, contendo diferentes exemplos para auxiliar na verificação.

Os testes são executados pelo comando:

```bash
make test
```

Quando todos os testes são concluídos sem falhas, o programa apresenta a mensagem:

```text
Todos os testes passaram!
```

Essa etapa permite identificar erros durante o desenvolvimento e verificar se alterações realizadas em um módulo comprometem o funcionamento de outras partes do trabalho.

## 6. Integrantes

| |
|---|
| Alan Gomes Dias Filho |
| Clebson Morais da Silva |
| Diogo Manoel Moreira Costa |
| Matheus Soares de Miranda |
| Nicolas Freitas Rocha Bonfim |
| Paulo Cesar Leal da Silva |
| Thalisson Emanuel da Silva Lima |