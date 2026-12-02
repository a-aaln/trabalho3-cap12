
CC = gcc
CFLAGS = -Wall -Wextra -std=gnu11 -g -Isrc

FONTES = src/frequencias.c src/heap.c src/arvore.c src/codigos.c src/decodificacao.c

all: huffman

huffman: src/main.c $(FONTES) src/huffman.h
	$(CC) $(CFLAGS) -o $@ src/main.c $(FONTES)

testes: tests/testes.c $(FONTES) src/huffman.h
	$(CC) $(CFLAGS) -o $@ tests/testes.c $(FONTES)

test: testes
	./testes

clean:
	rm -f huffman testes

.PHONY: all test clean

