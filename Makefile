CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11 -g -Isrc
LIB = src/frequencias.c src/heap.c src/arvore.c src/codigos.c src/decodificacao.c

all: huffman

huffman: src/main.c $(LIB)
	$(CC) $(CFLAGS) -o $@ $^

testes: tests/testes.c $(LIB)
	$(CC) $(CFLAGS) -o $@ $^

test: testes
	./testes

clean:
	rm -f huffman testes

.PHONY: all test clean
