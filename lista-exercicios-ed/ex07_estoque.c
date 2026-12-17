/*
 * Exercicio 7 - Sistema de busca de produtos em um estoque
 * Estrutura: ARVORE BINARIA DE BUSCA (ABB), chave = codigo do produto
 *
 * Regra da ABB: para cada no, tudo que esta na subarvore esquerda tem
 * codigo MENOR e tudo que esta na direita tem codigo MAIOR.
 * Requisito: nao permitir codigos duplicados.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_NOME 50

typedef struct {
    int codigo;
    char nome[TAM_NOME];
    int quantidade;
    double preco;
} Produto;

typedef struct No {
    Produto dados;
    struct No *esq;
    struct No *dir;
} No;

/* Insere o produto. *status: 1 = inserido, 0 = codigo duplicado, -1 = sem memoria.
 * Retorna a (possivel nova) raiz da subarvore. */
No *inserirProduto(No *raiz, const Produto *p, int *status) {
    if (raiz == NULL) {
        No *novo = malloc(sizeof *novo);
        if (novo == NULL) {
            *status = -1;
            return NULL;
        }
        novo->dados = *p;
        novo->esq = NULL;
        novo->dir = NULL;
        *status = 1;
        return novo;
    }
    if (p->codigo < raiz->dados.codigo)
        raiz->esq = inserirProduto(raiz->esq, p, status);
    else if (p->codigo > raiz->dados.codigo)
        raiz->dir = inserirProduto(raiz->dir, p, status);
    else
        *status = 0;                   /* codigo duplicado */
    return raiz;
}

/* Busca iterativa: a cada passo descarta metade (se a arvore for equilibrada). */
No *pesquisarProduto(No *raiz, int codigo) {
    while (raiz != NULL && raiz->dados.codigo != codigo)
        raiz = (codigo < raiz->dados.codigo) ? raiz->esq : raiz->dir;
    return raiz;
}

int atualizarQuantidade(No *raiz, int codigo, int novaQuantidade) {
    No *alvo = pesquisarProduto(raiz, codigo);
    if (alvo == NULL)
        return 0;
    alvo->dados.quantidade = novaQuantidade;
    return 1;
}

void exibirProduto(const Produto *p) {
    printf("[%3d] %-22s | estoque: %3d | R$ %8.2f\n",
           p->codigo, p->nome, p->quantidade, p->preco);
}

/* Em ordem (esquerda, no, direita) -> codigos crescentes. */
void exibirCrescente(const No *raiz) {
    if (raiz == NULL)
        return;
    exibirCrescente(raiz->esq);
    exibirProduto(&raiz->dados);
    exibirCrescente(raiz->dir);
}

/* Em ordem invertida (direita, no, esquerda) -> codigos decrescentes. */
void exibirDecrescente(const No *raiz) {
    if (raiz == NULL)
        return;
    exibirDecrescente(raiz->dir);
    exibirProduto(&raiz->dados);
    exibirDecrescente(raiz->esq);
}

int contarProdutos(const No *raiz) {
    if (raiz == NULL)
        return 0;
    return 1 + contarProdutos(raiz->esq) + contarProdutos(raiz->dir);
}

/* O menor codigo esta no no mais a esquerda. */
const No *menorProduto(const No *raiz) {
    if (raiz == NULL)
        return NULL;
    while (raiz->esq != NULL)
        raiz = raiz->esq;
    return raiz;
}

/* O maior codigo esta no no mais a direita. */
const No *maiorProduto(const No *raiz) {
    if (raiz == NULL)
        return NULL;
    while (raiz->dir != NULL)
        raiz = raiz->dir;
    return raiz;
}

/* Pos-ordem: libera os filhos antes do pai. */
No *liberarArvore(No *raiz) {
    if (raiz != NULL) {
        liberarArvore(raiz->esq);
        liberarArvore(raiz->dir);
        free(raiz);
    }
    return NULL;
}

static No *cadastrar(No *raiz, int codigo, const char *nome, int qtd, double preco) {
    Produto p;
    int status;

    p.codigo = codigo;
    strncpy(p.nome, nome, TAM_NOME - 1);
    p.nome[TAM_NOME - 1] = '\0';
    p.quantidade = qtd;
    p.preco = preco;

    raiz = inserirProduto(raiz, &p, &status);
    if (status == 0)
        printf("Cadastro recusado: o codigo %d ja existe.\n", codigo);
    else if (status < 0)
        printf("Erro: memoria insuficiente.\n");
    return raiz;
}

int main(void) {
    No *estoque = NULL;

    printf("=== Estoque: arvore binaria de busca ===\n\n");

    printf("--- Cadastro de produtos ---\n");
    estoque = cadastrar(estoque, 50, "Teclado mecanico", 15, 249.90);
    estoque = cadastrar(estoque, 30, "Mouse sem fio", 40, 79.90);
    estoque = cadastrar(estoque, 70, "Monitor 24 pol", 8, 899.00);
    estoque = cadastrar(estoque, 20, "Cabo HDMI", 100, 24.50);
    estoque = cadastrar(estoque, 40, "Webcam HD", 12, 159.00);
    estoque = cadastrar(estoque, 60, "Headset", 25, 189.90);
    estoque = cadastrar(estoque, 80, "Notebook", 5, 3899.00);
    printf("Produtos cadastrados: %d\n", contarProdutos(estoque));

    printf("\n--- Codigo duplicado ---\n");
    estoque = cadastrar(estoque, 40, "Outro produto", 1, 1.00);
    printf("Produtos cadastrados: %d\n", contarProdutos(estoque));

    printf("\n--- Pesquisa pelo codigo ---\n");
    No *achado = pesquisarProduto(estoque, 60);
    if (achado != NULL) {
        printf("Encontrado: ");
        exibirProduto(&achado->dados);
    }
    if (pesquisarProduto(estoque, 99) == NULL)
        printf("Codigo 99 nao encontrado.\n");

    printf("\n--- Atualizando a quantidade do produto 70 (8 -> 20) ---\n");
    if (atualizarQuantidade(estoque, 70, 20))
        exibirProduto(&pesquisarProduto(estoque, 70)->dados);
    if (!atualizarQuantidade(estoque, 99, 1))
        printf("Codigo 99 nao encontrado: nada atualizado.\n");

    printf("\n--- Ordem crescente de codigo ---\n");
    exibirCrescente(estoque);

    printf("\n--- Ordem decrescente de codigo ---\n");
    exibirDecrescente(estoque);

    printf("\n--- Menor e maior codigo ---\n");
    printf("Menor: ");
    exibirProduto(&menorProduto(estoque)->dados);
    printf("Maior: ");
    exibirProduto(&maiorProduto(estoque)->dados);

    estoque = liberarArvore(estoque);
    printf("\nMemoria liberada. Produtos: %d\n", contarProdutos(estoque));
    return 0;
}
