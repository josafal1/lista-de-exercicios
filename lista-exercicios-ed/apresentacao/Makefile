CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -g

all: arvore_abb grafo

%: %.c
	$(CC) $(CFLAGS) $< -o $@

run: all
	./arvore_abb
	@echo
	./grafo

clean:
	rm -f arvore_abb grafo
