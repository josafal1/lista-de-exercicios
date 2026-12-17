/*
 * Exercicio 10 - Gerenciamento de chamados de suporte tecnico
 *
 * Tres estruturas trabalhando juntas:
 *   LISTA simplesmente encadeada : guarda TODOS os chamados (dono dos dados)
 *   FILA dinamica                : ordem de atendimento (FIFO), guarda o codigo
 *   ARVORE binaria de busca      : localiza um chamado pelo codigo em O(log n);
 *                                  cada no da arvore guarda o codigo e um
 *                                  ponteiro para o no correspondente da lista
 *
 * Fluxo de atendimento: sai o codigo do inicio da fila -> a arvore encontra o
 * chamado -> a situacao e atualizada diretamente no no da lista.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_NOME 50
#define TAM_DESC 100
#define TAM_DATA 11

typedef enum { AGUARDANDO = 0, ATENDIDO = 1 } Situacao;

typedef struct {
    int codigo;
    char solicitante[TAM_NOME];
    char descricao[TAM_DESC];
    char dataAbertura[TAM_DATA];     /* dd/mm/aaaa */
    Situacao situacao;
} Chamado;

/* ---------- Lista simplesmente encadeada ---------- */
typedef struct NoLista {
    Chamado dados;
    struct NoLista *proximo;
} NoLista;

typedef struct {
    NoLista *inicio;
    NoLista *fim;                    /* inserir no fim e O(1) e preserva a ordem */
    int tamanho;
} Lista;

/* ---------- Fila dinamica (codigos dos chamados aguardando) ---------- */
typedef struct NoFila {
    int codigo;
    struct NoFila *proximo;
} NoFila;

typedef struct {
    NoFila *inicio;
    NoFila *fim;
    int tamanho;
} Fila;

/* ---------- Arvore binaria de busca (codigo -> no da lista) ---------- */
typedef struct NoArvore {
    int codigo;
    NoLista *chamado;                /* nao e dono: a lista libera o chamado */
    struct NoArvore *esq;
    struct NoArvore *dir;
} NoArvore;

/* Sistema completo, para passar tudo em um unico ponteiro */
typedef struct {
    Lista lista;
    Fila fila;
    NoArvore *arvore;
} Sistema;

/* ===================== ARVORE ===================== */

/* Insere (codigo, ponteiro para o no da lista). Retorna a raiz. */
NoArvore *arvoreInserir(NoArvore *raiz, int codigo, NoLista *chamado, int *ok) {
    if (raiz == NULL) {
        NoArvore *novo = malloc(sizeof *novo);
        if (novo == NULL) {
            *ok = 0;
            return NULL;
        }
        novo->codigo = codigo;
        novo->chamado = chamado;
        novo->esq = NULL;
        novo->dir = NULL;
        *ok = 1;
        return novo;
    }
    if (codigo < raiz->codigo)
        raiz->esq = arvoreInserir(raiz->esq, codigo, chamado, ok);
    else if (codigo > raiz->codigo)
        raiz->dir = arvoreInserir(raiz->dir, codigo, chamado, ok);
    else
        *ok = 0;
    return raiz;
}

/* Retorna o no da lista que contem o chamado, ou NULL. */
NoLista *arvoreBuscar(const NoArvore *raiz, int codigo) {
    while (raiz != NULL && raiz->codigo != codigo)
        raiz = (codigo < raiz->codigo) ? raiz->esq : raiz->dir;
    return raiz == NULL ? NULL : raiz->chamado;
}

NoArvore *arvoreLiberar(NoArvore *raiz) {
    if (raiz != NULL) {
        arvoreLiberar(raiz->esq);
        arvoreLiberar(raiz->dir);
        free(raiz);
    }
    return NULL;
}

/* ===================== FILA ===================== */

int filaInserir(Fila *f, int codigo) {
    NoFila *novo = malloc(sizeof *novo);
    if (novo == NULL)
        return 0;
    novo->codigo = codigo;
    novo->proximo = NULL;
    if (f->inicio == NULL)
        f->inicio = novo;
    else
        f->fim->proximo = novo;
    f->fim = novo;
    f->tamanho++;
    return 1;
}

int filaRemover(Fila *f, int *codigo) {
    if (f->inicio == NULL)
        return 0;
    NoFila *remover = f->inicio;
    *codigo = remover->codigo;
    f->inicio = remover->proximo;
    if (f->inicio == NULL)
        f->fim = NULL;
    free(remover);
    f->tamanho--;
    return 1;
}

void filaLiberar(Fila *f) {
    int descartado;
    while (filaRemover(f, &descartado))
        ;
}

/* ===================== LISTA ===================== */

/* Acrescenta no fim da lista e devolve o novo no (NULL se faltar memoria). */
NoLista *listaAdicionar(Lista *l, const Chamado *c) {
    NoLista *novo = malloc(sizeof *novo);
    if (novo == NULL)
        return NULL;
    novo->dados = *c;
    novo->proximo = NULL;
    if (l->inicio == NULL)
        l->inicio = novo;
    else
        l->fim->proximo = novo;
    l->fim = novo;
    l->tamanho++;
    return novo;
}

void listaLiberar(Lista *l) {
    NoLista *aux = l->inicio;
    while (aux != NULL) {
        NoLista *proximo = aux->proximo;
        free(aux);
        aux = proximo;
    }
    l->inicio = NULL;
    l->fim = NULL;
    l->tamanho = 0;
}

/* ===================== SISTEMA ===================== */

void sistemaIniciar(Sistema *s) {
    s->lista.inicio = NULL;
    s->lista.fim = NULL;
    s->lista.tamanho = 0;
    s->fila.inicio = NULL;
    s->fila.fim = NULL;
    s->fila.tamanho = 0;
    s->arvore = NULL;
}

/* Registra um chamado: lista + arvore + fila.
 * Retorna 1 (ok), 0 (codigo ja existe) ou -1 (sem memoria). */
int registrarChamado(Sistema *s, int codigo, const char *solicitante,
                     const char *descricao, const char *data) {
    if (arvoreBuscar(s->arvore, codigo) != NULL)
        return 0;

    Chamado c;
    c.codigo = codigo;
    strncpy(c.solicitante, solicitante, TAM_NOME - 1);
    c.solicitante[TAM_NOME - 1] = '\0';
    strncpy(c.descricao, descricao, TAM_DESC - 1);
    c.descricao[TAM_DESC - 1] = '\0';
    strncpy(c.dataAbertura, data, TAM_DATA - 1);
    c.dataAbertura[TAM_DATA - 1] = '\0';
    c.situacao = AGUARDANDO;

    NoLista *no = listaAdicionar(&s->lista, &c);          /* 1) lista */
    if (no == NULL)
        return -1;

    int ok;
    s->arvore = arvoreInserir(s->arvore, codigo, no, &ok); /* 2) arvore */
    if (!ok)
        return -1;      /* chamado fica na lista, mas sem indice (caso raro) */

    if (!filaInserir(&s->fila, codigo))                    /* 3) fila */
        return -1;
    return 1;
}

static const char *textoSituacao(Situacao st) {
    return st == AGUARDANDO ? "Aguardando atendimento" : "Atendido";
}

void exibirChamado(const Chamado *c) {
    printf("#%-3d | %-10s | %-12s | %-24s | %s\n", c->codigo, c->dataAbertura,
           c->solicitante, c->descricao, textoSituacao(c->situacao));
}

/* Pesquisa pela ARVORE (nao percorre a lista). */
const Chamado *pesquisarChamado(const Sistema *s, int codigo) {
    NoLista *no = arvoreBuscar(s->arvore, codigo);
    return no == NULL ? NULL : &no->dados;
}

/* Atende o proximo da fila e atualiza a situacao no no da lista.
 * Retorna 1 se atendeu algum chamado e 0 se a fila estava vazia. */
int atenderProximo(Sistema *s, int *codigoAtendido) {
    int codigo;
    if (!filaRemover(&s->fila, &codigo))
        return 0;

    NoLista *no = arvoreBuscar(s->arvore, codigo);     /* acha o no da lista */
    if (no != NULL)
        no->dados.situacao = ATENDIDO;                  /* atualiza na lista */
    *codigoAtendido = codigo;
    return 1;
}

/* filtro: -1 = todos, AGUARDANDO ou ATENDIDO. Retorna quantos foram exibidos. */
int exibirChamados(const Sistema *s, int filtro) {
    int exibidos = 0;
    for (const NoLista *aux = s->lista.inicio; aux != NULL; aux = aux->proximo) {
        if (filtro < 0 || (int)aux->dados.situacao == filtro) {
            exibirChamado(&aux->dados);
            exibidos++;
        }
    }
    if (exibidos == 0)
        printf("(nenhum chamado)\n");
    return exibidos;
}

int contarPorSituacao(const Sistema *s, Situacao st) {
    int total = 0;
    for (const NoLista *aux = s->lista.inicio; aux != NULL; aux = aux->proximo)
        if (aux->dados.situacao == st)
            total++;
    return total;
}

void encerrarSistema(Sistema *s) {
    listaLiberar(&s->lista);
    filaLiberar(&s->fila);
    s->arvore = arvoreLiberar(s->arvore);
}

static void mostrarContagem(const Sistema *s) {
    printf("Total: %d | Aguardando: %d | Atendidos: %d\n", s->lista.tamanho,
           contarPorSituacao(s, AGUARDANDO), contarPorSituacao(s, ATENDIDO));
}

int main(void) {
    Sistema sis;
    int codigo;

    sistemaIniciar(&sis);
    printf("=== Suporte tecnico: lista + fila + arvore binaria de busca ===\n\n");

    printf("--- Registrando chamados ---\n");
    registrarChamado(&sis, 105, "Marcia", "Impressora sem toner", "10/12/2026");
    registrarChamado(&sis, 102, "Rogerio", "Sem acesso a rede", "10/12/2026");
    registrarChamado(&sis, 110, "Helena", "Sistema nao abre", "11/12/2026");
    registrarChamado(&sis, 101, "Diego", "PC nao liga", "12/12/2026");
    registrarChamado(&sis, 108, "Patricia", "Trocar mouse", "12/12/2026");
    if (registrarChamado(&sis, 102, "Outro", "Codigo repetido", "13/12/2026") == 0)
        printf("Chamado 102 recusado: codigo ja cadastrado.\n");
    mostrarContagem(&sis);

    printf("\n--- Todos os chamados ---\n");
    exibirChamados(&sis, -1);

    printf("\n--- Pesquisa pela arvore ---\n");
    const Chamado *achado = pesquisarChamado(&sis, 110);
    if (achado != NULL) {
        printf("Codigo 110: ");
        exibirChamado(achado);
    }
    if (pesquisarChamado(&sis, 999) == NULL)
        printf("Codigo 999: nao encontrado.\n");

    printf("\n--- Atendendo 2 chamados (ordem de chegada) ---\n");
    for (int i = 0; i < 2; i++) {
        if (atenderProximo(&sis, &codigo)) {
            printf("Atendido o chamado %d -> ", codigo);
            exibirChamado(pesquisarChamado(&sis, codigo));
        }
    }

    printf("\n--- Somente aguardando atendimento ---\n");
    exibirChamados(&sis, AGUARDANDO);

    printf("\n--- Somente atendidos ---\n");
    exibirChamados(&sis, ATENDIDO);

    printf("\n--- Quantidade por situacao ---\n");
    mostrarContagem(&sis);

    printf("\n--- Atendendo todo o restante ---\n");
    while (atenderProximo(&sis, &codigo))
        printf("Atendido o chamado %d\n", codigo);
    if (!atenderProximo(&sis, &codigo))
        printf("Fila vazia: nenhum chamado aguardando.\n");
    mostrarContagem(&sis);

    printf("\n--- Novo chamado depois de esvaziar a fila ---\n");
    registrarChamado(&sis, 120, "Luana", "Instalar programa", "14/12/2026");
    mostrarContagem(&sis);

    printf("\n--- Encerrando o sistema ---\n");
    encerrarSistema(&sis);
    printf("Memoria liberada (lista, fila e arvore).\n");
    return 0;
}
