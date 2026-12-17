/*
 * Exercicio 9 - Analise de desempenho de arvores binarias
 * Estrutura: ARVORE BINARIA DE BUSCA (ABB) de numeros inteiros
 *
 * Convencao de altura usada aqui: numero de NIVEIS da arvore.
 *   arvore vazia = 0, arvore com um unico no = 1.
 * (Contando arestas, subtraia 1 do valor mostrado.)
 *
 * Uso: ./ex09_analise_abb            -> roda as sequencias A e B e depois
 *                                       pede uma sequencia digitada pelo usuario
 *      ./ex09_analise_abb 5 3 8 1    -> analisa a sequencia passada na linha de comando
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

/* Insere ignorando repetidos. Retorna a raiz da subarvore. */
No *inserir(No *raiz, int valor) {
    if (raiz == NULL) {
        No *novo = malloc(sizeof *novo);
        if (novo == NULL) {
            fprintf(stderr, "Erro: memoria insuficiente.\n");
            return NULL;
        }
        novo->valor = valor;
        novo->esq = NULL;
        novo->dir = NULL;
        return novo;
    }
    if (valor < raiz->valor)
        raiz->esq = inserir(raiz->esq, valor);
    else if (valor > raiz->valor)
        raiz->dir = inserir(raiz->dir, valor);
    return raiz;
}

void preOrdem(const No *raiz) {            /* no, esquerda, direita */
    if (raiz == NULL)
        return;
    printf("%d ", raiz->valor);
    preOrdem(raiz->esq);
    preOrdem(raiz->dir);
}

void emOrdem(const No *raiz) {             /* esquerda, no, direita */
    if (raiz == NULL)
        return;
    emOrdem(raiz->esq);
    printf("%d ", raiz->valor);
    emOrdem(raiz->dir);
}

void posOrdem(const No *raiz) {            /* esquerda, direita, no */
    if (raiz == NULL)
        return;
    posOrdem(raiz->esq);
    posOrdem(raiz->dir);
    printf("%d ", raiz->valor);
}

int altura(const No *raiz) {
    if (raiz == NULL)
        return 0;
    int he = altura(raiz->esq);
    int hd = altura(raiz->dir);
    return 1 + (he > hd ? he : hd);
}

int contarNos(const No *raiz) {
    if (raiz == NULL)
        return 0;
    return 1 + contarNos(raiz->esq) + contarNos(raiz->dir);
}

int contarFolhas(const No *raiz) {
    if (raiz == NULL)
        return 0;
    if (raiz->esq == NULL && raiz->dir == NULL)
        return 1;
    return contarFolhas(raiz->esq) + contarFolhas(raiz->dir);
}

int contarUmFilho(const No *raiz) {
    if (raiz == NULL)
        return 0;
    int soma = contarUmFilho(raiz->esq) + contarUmFilho(raiz->dir);
    if ((raiz->esq == NULL) != (raiz->dir == NULL))
        soma++;
    return soma;
}

int contarDoisFilhos(const No *raiz) {
    if (raiz == NULL)
        return 0;
    int soma = contarDoisFilhos(raiz->esq) + contarDoisFilhos(raiz->dir);
    if (raiz->esq != NULL && raiz->dir != NULL)
        soma++;
    return soma;
}

int menor(const No *raiz) {
    while (raiz->esq != NULL)
        raiz = raiz->esq;
    return raiz->valor;
}

int maior(const No *raiz) {
    while (raiz->dir != NULL)
        raiz = raiz->dir;
    return raiz->valor;
}

/* Desenho na horizontal: raiz a esquerda, maiores em cima. */
static void desenhar(const No *raiz, int nivel) {
    if (raiz == NULL)
        return;
    desenhar(raiz->dir, nivel + 1);
    printf("%*s%d\n", nivel * 5, "", raiz->valor);
    desenhar(raiz->esq, nivel + 1);
}

No *liberarArvore(No *raiz) {
    if (raiz != NULL) {
        liberarArvore(raiz->esq);
        liberarArvore(raiz->dir);
        free(raiz);
    }
    return NULL;
}

/* Altura minima possivel para n nos: menor h tal que 2^h - 1 >= n. */
static int alturaMinima(int n) {
    int h = 0;
    long capacidade = 0;
    while (capacidade < n) {
        h++;
        capacidade = (1L << h) - 1;
    }
    return h;
}

static void analisar(const char *nome, const int v[], int n) {
    No *raiz = NULL;

    printf("==== %s ====\n", nome);
    printf("Insercao: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", v[i]);
        raiz = inserir(raiz, v[i]);
    }
    printf("\n\n");

    if (raiz == NULL) {
        printf("(arvore vazia)\n\n");
        return;
    }

    printf("Forma da arvore (raiz a esquerda; cima = maiores):\n");
    desenhar(raiz, 0);

    printf("\nPre-ordem : "); preOrdem(raiz);  printf("\n");
    printf("Em ordem  : "); emOrdem(raiz);   printf("\n");
    printf("Pos-ordem : "); posOrdem(raiz);  printf("\n\n");

    int nos = contarNos(raiz);
    printf("Nos                      : %d\n", nos);
    printf("Altura (niveis)          : %d (minima possivel com %d nos: %d)\n",
           altura(raiz), nos, alturaMinima(nos));
    printf("Folhas                   : %d\n", contarFolhas(raiz));
    printf("Nos com apenas um filho  : %d\n", contarUmFilho(raiz));
    printf("Nos com dois filhos      : %d\n", contarDoisFilhos(raiz));
    printf("Menor elemento           : %d\n", menor(raiz));
    printf("Maior elemento           : %d\n\n", maior(raiz));

    liberarArvore(raiz);
}

static void comparacao(void) {
    printf("==== Comparacao A x B ====\n");
    printf("As duas sequencias tem os MESMOS 7 valores; so a ordem de insercao muda.\n\n");
    printf("A (crescente): cada valor e maior que todos os anteriores e vai sempre\n");
    printf("  para a direita. A arvore vira uma 'lista' inclinada: altura 7 (= n),\n");
    printf("  1 folha, 6 nos com um filho e nenhum com dois. Buscar o 70 exige 7\n");
    printf("  comparacoes: custo O(n).\n\n");
    printf("B (a mediana primeiro): o 40 na raiz divide os valores ao meio, e o mesmo\n");
    printf("  acontece em cada subarvore. A arvore e completa: altura 3 (= log2(n+1)),\n");
    printf("  4 folhas, 0 nos com um filho e 3 com dois. Qualquer busca faz no maximo\n");
    printf("  3 comparacoes: custo O(log n).\n\n");
    printf("Conclusao: a ABB nao se equilibra sozinha. Dados ja ordenados degeneram a\n");
    printf("  arvore; para garantir O(log n) usam-se arvores balanceadas (AVL, rubro-negra).\n\n");
}

int main(int argc, char *argv[]) {
    if (argc > 1) {
        int *v = malloc((size_t)(argc - 1) * sizeof *v);
        if (v == NULL)
            return EXIT_FAILURE;
        for (int i = 1; i < argc; i++)
            v[i - 1] = atoi(argv[i]);
        analisar("Sequencia informada", v, argc - 1);
        free(v);
        return EXIT_SUCCESS;
    }

    const int seqA[] = {10, 20, 30, 40, 50, 60, 70};
    const int seqB[] = {40, 20, 60, 10, 30, 50, 70};

    analisar("Sequencia A: 10, 20, 30, 40, 50, 60, 70", seqA, 7);
    analisar("Sequencia B: 40, 20, 60, 10, 30, 50, 70", seqB, 7);
    comparacao();

    /* Sequencia digitada pelo usuario (opcional) */
    char linha[256];
    printf("Digite uma sequencia de inteiros separados por espaco (ou ENTER para sair): ");
    fflush(stdout);
    if (fgets(linha, sizeof linha, stdin) != NULL) {
        int digitados[100];
        int n = 0;
        char *fim;
        char *p = linha;

        while (n < 100) {
            long valor = strtol(p, &fim, 10);
            if (fim == p)
                break;
            digitados[n++] = (int)valor;
            p = fim;
        }
        if (n > 0) {
            printf("\n");
            analisar("Sequencia digitada", digitados, n);
        }
    }
    return EXIT_SUCCESS;
}
