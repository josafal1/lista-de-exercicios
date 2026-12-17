/*
 * Exercicio 8 - Remocao de registros de uma arvore
 * Estrutura: ARVORE BINARIA DE BUSCA (ABB), chave = codigo do pedido
 *
 * A remocao trata os tres casos:
 *   1) no folha            -> apenas libera o no
 *   2) no com um filho     -> o filho ocupa o lugar do no removido
 *   3) no com dois filhos  -> troca pelo sucessor em ordem (menor valor da
 *                             subarvore direita) e remove o sucessor
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_CLIENTE 50
#define TAM_SITUACAO 20

typedef struct {
    int codigo;
    char cliente[TAM_CLIENTE];
    double valorTotal;
    char situacao[TAM_SITUACAO];
} Pedido;

typedef struct No {
    Pedido dados;
    struct No *esq;
    struct No *dir;
} No;

/* *status: 1 = inserido, 0 = codigo repetido, -1 = sem memoria */
No *inserirPedido(No *raiz, const Pedido *p, int *status) {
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
        raiz->esq = inserirPedido(raiz->esq, p, status);
    else if (p->codigo > raiz->dados.codigo)
        raiz->dir = inserirPedido(raiz->dir, p, status);
    else
        *status = 0;
    return raiz;
}

No *pesquisarPedido(No *raiz, int codigo) {
    while (raiz != NULL && raiz->dados.codigo != codigo)
        raiz = (codigo < raiz->dados.codigo) ? raiz->esq : raiz->dir;
    return raiz;
}

static No *menorNo(No *raiz) {
    while (raiz->esq != NULL)
        raiz = raiz->esq;
    return raiz;
}

/* Remove o pedido e devolve a nova raiz da subarvore. *removido = 1 se achou. */
No *removerPedido(No *raiz, int codigo, int *removido) {
    if (raiz == NULL) {
        *removido = 0;
        return NULL;
    }

    if (codigo < raiz->dados.codigo) {
        raiz->esq = removerPedido(raiz->esq, codigo, removido);
    } else if (codigo > raiz->dados.codigo) {
        raiz->dir = removerPedido(raiz->dir, codigo, removido);
    } else {
        *removido = 1;

        /* Casos 1 e 2: no folha ou com apenas um filho */
        if (raiz->esq == NULL) {
            No *filho = raiz->dir;      /* NULL se for folha */
            free(raiz);
            return filho;
        }
        if (raiz->dir == NULL) {
            No *filho = raiz->esq;
            free(raiz);
            return filho;
        }

        /* Caso 3: dois filhos. Copia o sucessor para este no e remove
         * o sucessor da subarvore direita (ele tem no maximo um filho). */
        No *sucessor = menorNo(raiz->dir);
        raiz->dados = sucessor->dados;
        int ignorado;
        raiz->dir = removerPedido(raiz->dir, sucessor->dados.codigo, &ignorado);
    }
    return raiz;
}

void exibirPedido(const Pedido *p) {
    printf("[%3d] %-18s | R$ %9.2f | %s\n", p->codigo, p->cliente, p->valorTotal, p->situacao);
}

void exibirCrescente(const No *raiz) {
    if (raiz == NULL)
        return;
    exibirCrescente(raiz->esq);
    exibirPedido(&raiz->dados);
    exibirCrescente(raiz->dir);
}

int contarPedidos(const No *raiz) {
    if (raiz == NULL)
        return 0;
    return 1 + contarPedidos(raiz->esq) + contarPedidos(raiz->dir);
}

int contarFolhas(const No *raiz) {
    if (raiz == NULL)
        return 0;
    if (raiz->esq == NULL && raiz->dir == NULL)
        return 1;
    return contarFolhas(raiz->esq) + contarFolhas(raiz->dir);
}

/* Mostra a forma da arvore (raiz a esquerda, filhos recuados). */
static void desenhar(const No *raiz, int nivel) {
    if (raiz == NULL)
        return;
    desenhar(raiz->dir, nivel + 1);
    printf("%*s%d\n", nivel * 6, "", raiz->dados.codigo);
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

static No *cadastrar(No *raiz, int codigo, const char *cliente, double valor, const char *situacao) {
    Pedido p;
    int status;

    p.codigo = codigo;
    strncpy(p.cliente, cliente, TAM_CLIENTE - 1);
    p.cliente[TAM_CLIENTE - 1] = '\0';
    p.valorTotal = valor;
    strncpy(p.situacao, situacao, TAM_SITUACAO - 1);
    p.situacao[TAM_SITUACAO - 1] = '\0';

    raiz = inserirPedido(raiz, &p, &status);
    if (status == 0)
        printf("Pedido %d recusado: codigo ja existe.\n", codigo);
    else if (status < 0)
        printf("Erro: memoria insuficiente.\n");
    return raiz;
}

static No *remover(No *raiz, int codigo, const char *caso) {
    int removido;
    raiz = removerPedido(raiz, codigo, &removido);
    printf("Remover %d (%s): %s\n", codigo, caso, removido ? "removido" : "nao encontrado");
    return raiz;
}

static void estado(const No *raiz) {
    printf("Pedidos: %d | Folhas: %d\n", contarPedidos(raiz), contarFolhas(raiz));
    desenhar(raiz, 0);
}

int main(void) {
    No *pedidos = NULL;

    printf("=== Pedidos: remocao em arvore binaria de busca ===\n\n");

    printf("--- Cadastro ---\n");
    pedidos = cadastrar(pedidos, 50, "Marcos Silva", 320.00, "Pago");
    pedidos = cadastrar(pedidos, 30, "Livia Rocha", 150.50, "Enviado");
    pedidos = cadastrar(pedidos, 70, "Paulo Mendes", 89.90, "Aguardando");
    pedidos = cadastrar(pedidos, 20, "Sara Lopes", 560.00, "Pago");
    pedidos = cadastrar(pedidos, 40, "Rafael Costa", 42.00, "Enviado");
    pedidos = cadastrar(pedidos, 60, "Tania Freitas", 1200.00, "Aguardando");
    pedidos = cadastrar(pedidos, 80, "Diego Braga", 75.30, "Pago");
    pedidos = cadastrar(pedidos, 65, "Elisa Nunes", 230.00, "Pago");
    pedidos = cadastrar(pedidos, 50, "Duplicado", 1.00, "Pago");

    printf("\n--- Pedidos em ordem crescente de codigo ---\n");
    exibirCrescente(pedidos);

    printf("\n--- Forma da arvore (raiz a esquerda; cima = maiores) ---\n");
    estado(pedidos);

    printf("\n--- Pesquisa ---\n");
    No *achado = pesquisarPedido(pedidos, 65);
    if (achado != NULL) {
        printf("Encontrado: ");
        exibirPedido(&achado->dados);
    }
    if (pesquisarPedido(pedidos, 11) == NULL)
        printf("Pedido 11 nao encontrado.\n");

    printf("\n--- Caso 1: remover no folha (20) ---\n");
    pedidos = remover(pedidos, 20, "folha");
    estado(pedidos);

    printf("\n--- Caso 2: remover no com um filho ---\n");
    printf("(primeiro tira a folha 80; assim o 70 fica apenas com o filho 60)\n");
    pedidos = remover(pedidos, 80, "folha");
    pedidos = remover(pedidos, 70, "um filho");
    estado(pedidos);

    printf("\n--- Caso 3: remover no com dois filhos (a raiz, 50) ---\n");
    pedidos = remover(pedidos, 50, "dois filhos");
    estado(pedidos);

    printf("\n--- Remover codigo inexistente ---\n");
    pedidos = remover(pedidos, 999, "inexistente");

    printf("\n--- Pedidos restantes em ordem crescente ---\n");
    exibirCrescente(pedidos);

    pedidos = liberarArvore(pedidos);
    return 0;
}
