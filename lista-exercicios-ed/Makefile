CC = gcc
CFLAGS = -std=c99 -Wall -Wextra -pedantic -g

PROGRAMAS = ex01_clinica ex02_impressao ex03_estacionamento ex04_biblioteca \
            ex05_playlist ex06_disciplinas ex07_estoque ex08_pedidos \
            ex09_analise_abb ex10_chamados

all: $(PROGRAMAS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

# Executa todos (o ex09 recebe ENTER vazio para nao esperar digitacao)
run: all
	@for p in $(PROGRAMAS); do \
		echo; echo "################ $$p ################"; \
		./$$p < /dev/null || exit 1; \
	done

# Verifica vazamentos de memoria com valgrind
valgrind: all
	@for p in $(PROGRAMAS); do \
		valgrind -q --leak-check=full --error-exitcode=1 ./$$p < /dev/null > /dev/null || exit 1; \
		echo "$$p: sem erros de memoria"; \
	done

clean:
	rm -f $(PROGRAMAS)
