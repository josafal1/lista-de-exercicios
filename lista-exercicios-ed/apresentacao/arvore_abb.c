/*
 * Capitulo 7 - Estruturas de dados do tipo arvore
 * Arvore binaria de busca (ABB): insercao, busca, percursos, altura e remocao.
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

/* ---- Insercao: desce ate achar um lugar vazio. Custo O(h) ---- */
No *inserir(No *raiz, int valor) {
    if (raiz == NULL) {
        No *novo = malloc(sizeof *novo);
        if (novo == NULL) exit(EXIT_FAILURE);
        novo->valor = valor;
        novo->esq = novo->dir = NULL;
        return novo;
    }
    if (valor < raiz->valor)
        raiz->esq = inserir(raiz->esq, valor);
    else if (valor > raiz->valor)
        raiz->dir = inserir(raiz->dir, valor);
    return raiz;
}

/* ---- Busca: a cada comparacao descarta uma subarvore. Custo O(h) ---- */
No *buscar(No *raiz, int valor) {
    while (raiz != NULL && raiz->valor != valor)
        raiz = (valor < raiz->valor) ? raiz->esq : raiz->dir;
    return raiz;
}

/* ---- Percursos em profundidade ---- */
void preOrdem(const No *r) { if (r) { printf("%d ", r->valor); preOrdem(r->esq); preOrdem(r->dir); } }
void emOrdem(const No *r)  { if (r) { emOrdem(r->esq); printf("%d ", r->valor); emOrdem(r->dir); } }
void posOrdem(const No *r) { if (r) { posOrdem(r->esq); posOrdem(r->dir); printf("%d ", r->valor); } }

/* ---- Altura (em niveis): vazia = 0 ---- */
int altura(const No *r) {
    if (r == NULL)
        return 0;
    int he = altura(r->esq), hd = altura(r->dir);
    return 1 + (he > hd ? he : hd);
}

/* ---- Remocao: tres casos ---- */
No *remover(No *raiz, int valor) {
    if (raiz == NULL) return NULL;
    if (valor < raiz->valor)      raiz->esq = remover(raiz->esq, valor);
    else if (valor > raiz->valor) raiz->dir = remover(raiz->dir, valor);
    else {
        /* casos 1 e 2: folha ou um filho -> o filho (ou NULL) sobe */
        if (!raiz->esq) { No *f = raiz->dir; free(raiz); return f; }
        if (!raiz->dir) { No *f = raiz->esq; free(raiz); return f; }
        /* caso 3: dois filhos -> copia o sucessor e o remove */
        No *suc = raiz->dir;
        while (suc->esq != NULL) suc = suc->esq;
        raiz->valor = suc->valor;
        raiz->dir = remover(raiz->dir, suc->valor);
    }
    return raiz;
}

No *liberar(No *r) {
    if (r) { liberar(r->esq); liberar(r->dir); free(r); }
    return NULL;
}

int main(void) {
    No *raiz = NULL;
    int valores[] = {50, 30, 70, 20, 40, 60, 80};

    for (int i = 0; i < 7; i++)
        raiz = inserir(raiz, valores[i]);

    printf("Pre-ordem: "); preOrdem(raiz); printf("\n");
    printf("Em ordem : "); emOrdem(raiz);  printf("\n");
    printf("Pos-ordem: "); posOrdem(raiz); printf("\n");
    printf("Altura: %d\n", altura(raiz));
    printf("Busca 60: %s | Busca 65: %s\n",
           buscar(raiz, 60) ? "achou" : "nao achou",
           buscar(raiz, 65) ? "achou" : "nao achou");

    raiz = remover(raiz, 20);   /* folha */
    raiz = remover(raiz, 30);   /* um filho (o 40) */
    raiz = remover(raiz, 50);   /* dois filhos (raiz) */
    printf("Apos remover 20, 30 e 50 -> em ordem: ");
    emOrdem(raiz);
    printf("\n");

    raiz = liberar(raiz);
    return 0;
}
