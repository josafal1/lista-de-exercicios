# Lista de Exercícios: Estrutura de Dados

Disciplina de Estrutura de Dados, Tecnologia em Sistemas para Internet, IFAC Campus Rio Branco.
Professor: Jonas Pontes. Estudante: Josafá Lira.

Todos os exercícios estão em linguagem C (C99), com alocação dinâmica, funções separadas para cada operação,
manipulação por ponteiros e liberação de toda a memória alocada. Cada `main()` executa uma demonstração que
exercita todas as funcionalidades pedidas no enunciado.

## Como compilar e executar

Linux/macOS (GCC e Make):

```bash
make                  # compila os 10 programas
./ex01_clinica        # roda um exercício
make run              # roda todos em sequência
make valgrind         # confere vazamentos de memória em todos
make clean
```

Windows (MinGW), exemplo para um exercício:

```bash
gcc -std=c99 -Wall -Wextra ex01_clinica.c -o ex01_clinica.exe
.\ex01_clinica.exe
```

Todos compilam sem avisos com `-Wall -Wextra -pedantic` e passam no Valgrind sem erros e sem vazamentos.

## Exercícios

| # | Arquivo | Estrutura | O que faz |
|---|---|---|---|
| 1 | `ex01_clinica.c` | Fila dinâmica | Senha sequencial, chamar próximo, consultar próximo, listar, contar, encerrar |
| 2 | `ex02_impressao.c` | Fila dinâmica | Enviar e imprimir documentos, consultar próximo, total de páginas pendentes, aviso de fila vazia |
| 3 | `ex03_estacionamento.c` | Fila dinâmica (limite 20) | Chegada, autorizar entrada, consultar, listar, contar, recusar cadastro com 20 na espera |
| 4 | `ex04_biblioteca.c` | Lista simplesmente encadeada | Cadastro no início e no fim, pesquisa, remoção, listagem, contagem, livros antes de um ano, código único |
| 5 | `ex05_playlist.c` | Lista duplamente encadeada | Adicionar no início/fim, remover por título, ordem direta e inversa, avançar/retornar, duração total |
| 6 | `ex06_disciplinas.c` | Lista simplesmente encadeada | Uma lista por estudante: adicionar sem repetir, remover, pesquisar, atualizar nota, carga horária, aprovadas |
| 7 | `ex07_estoque.c` | ABB | Cadastro sem duplicar, pesquisa, atualizar estoque, ordem crescente/decrescente, contagem, menor e maior código |
| 8 | `ex08_pedidos.c` | ABB | Inserir, pesquisar, remover (folha, um filho, dois filhos), listar, contar nós e folhas |
| 9 | `ex09_analise_abb.c` | ABB | Percursos, altura, folhas, nós com um e dois filhos, menor/maior, experimento A × B |
| 10 | `ex10_chamados.c` | Lista + Fila + ABB | Sistema de chamados com as três estruturas integradas |

## Decisões de projeto

- **Fila dinâmica (ex. 1, 2, 3):** lista encadeada com ponteiros para `inicio` e `fim`. Inserir no fim e remover do início custam O(1).
  O ponteiro `fim` é zerado quando a fila esvazia, para não ficar apontando para memória liberada.
- **Exercício 3:** a regra do enunciado foi seguida ao pé da letra: a fila representa somente quem espera vaga e aceita no máximo 20 veículos.
- **Exercício 5:** a música atual (`atual`) é o ponto de navegação. `avancar` e `retornar` usam `proximo` e `anterior` e avisam quando chegam ao fim ou ao início da lista.
  Se a música atual é removida, a seleção passa para a vizinha.
- **Exercício 6:** cada `Estudante` tem sua própria lista, então a mesma disciplina pode existir em estudantes diferentes, mas não duas vezes na lista do mesmo estudante.
  Aprovação: nota ≥ 7,0.
- **Exercício 8:** na remoção de nó com dois filhos, os dados do sucessor em ordem (menor nó da subárvore direita) são copiados para o nó e o sucessor é removido em seguida.
- **Exercício 10:** a lista é a dona dos dados. A fila guarda só o código do chamado e cada nó da árvore guarda o código e um ponteiro para o nó da lista.
  Ao atender, o código sai da fila, a árvore localiza o chamado e a situação é atualizada direto no nó da lista. Na hora de encerrar, cada estrutura é liberada uma única vez.

## Exercício 9: análise do experimento

Altura contada em **níveis** (árvore com um só nó = 1).

| | Sequência A (10, 20, 30, 40, 50, 60, 70) | Sequência B (40, 20, 60, 10, 30, 50, 70) |
|---|---|---|
| Formato | Lista inclinada para a direita | Árvore completa e equilibrada |
| Altura | **7** | **3** |
| Folhas | 1 | 4 |
| Nós com um filho | 6 | 0 |
| Nós com dois filhos | 0 | 3 |
| Pior busca | 7 comparações, O(n) | 3 comparações, O(log n) |
| Pré-ordem | 10 20 30 40 50 60 70 | 40 20 10 30 60 50 70 |
| Em ordem | 10 20 30 40 50 60 70 | 10 20 30 40 50 60 70 |
| Pós-ordem | 70 60 50 40 30 20 10 | 10 30 20 50 70 60 40 |

**Explicação.** As duas sequências têm os mesmos sete valores, e o percurso em ordem dá o mesmo resultado (valores ordenados) nas duas.
O que muda é a ordem de inserção. Na sequência A, cada número é maior que todos os anteriores e vai sempre para a direita da árvore,
então ela degenera numa lista encadeada: a altura é igual ao número de nós e buscar, inserir ou remover custa O(n).
Na sequência B, o 40 entra primeiro e divide os valores ao meio, e o mesmo acontece em cada subárvore, então a árvore fica completa,
com altura log₂(7+1) = 3 e operações em O(log n).
A ABB comum não se equilibra sozinha: dados que chegam já ordenados são o pior caso.
Para garantir O(log n) usam-se árvores balanceadas, como a AVL ou a rubro-negra.

Para testar outra sequência: `./ex09_analise_abb 5 3 8 1 4` ou digite os números quando o programa pedir.

## Material de apresentação (capítulos 7 e 8)

A pasta `apresentacao/` tem os códigos usados nos slides sobre árvores (`arvore_abb.c`: ABB com inserção, busca, percursos, altura e remoção) e grafos (`grafo.c`: lista de adjacência, BFS, DFS e Dijkstra). Para rodar: `cd apresentacao && make run`.
