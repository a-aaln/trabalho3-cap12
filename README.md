# Algoritmo de Huffman em C

Trabalho de Estrutura de Dados I (UESPI): Capítulo 12, Processamento de Cadeias.
Implementação do algoritmo de Huffman: conta as frequências dos caracteres de um
texto, constrói a árvore de Huffman, gera os códigos, codifica o texto e decodifica
de volta para conferir.

## Como compilar e executar

```bash
make                 # Compila o programa
./huffman            # Executa e solicita um texto
./huffman "seu texto aqui"  # Executa com um texto como argumento
make test            # Executa os testes
make clean           # Remove os executáveis
```
Requer `gcc` e `make`.

## Estrutura do projeto
| Arquivo | O que faz |
|---|---|
| `src/huffman.h` | Structs e protótipos |
| `src/main.c` | Fluxo completo do programa |
| `src/frequencias.c` | Contagem de frequências |
| `src/heap.c` | Heap mínimo (fila de prioridades) |
| `src/arvore.c` | Construção da árvore de Huffman |
| `src/codigos.c` | Geração de códigos, codificação e custo |
| `src/decodificacao.c` | Decodificação |
| `tests/` | Testes e casos de teste |

## Integrantes
| |
|---|
| Alan Gomes Dias Filho |
| Clebson Morais da Silva |
| Diogo Manoel Moreira Costa |
| Matheus Soares de Miranda |
| Nicolas Freitas Rocha Bonfim |
| Paulo Cesar Leal da Silva |
| Thalisson Emanuel da Silva Lima |