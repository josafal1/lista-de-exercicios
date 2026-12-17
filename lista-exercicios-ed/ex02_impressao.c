/*
 * Exercicio 2 - Gerenciamento de impressao em um laboratorio
 * Estrutura: FILA DINAMICA (lista encadeada com ponteiros para inicio e fim)
 *
 * A impressora processa um documento por vez, na ordem de chegada (FIFO).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_ARQUIVO 60
#define TAM_ESTUDANTE 50

typedef struct {
    char arquivo[TAM_ARQUIVO];
    char estudante[TAM_ESTUDANTE];
    int paginas;
} Documento;

typedef struct No {
    Documento dados;
    struct No *proximo;
} No;

typedef struct {
    No *inicio;
    No *fim;
    int tamanho;
} Fila;

void filaIniciar(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
    f->tamanho = 0;
}

int filaVazia(const Fila *f) {
    return f->inicio == NULL;
}

/* Envia um documento para o fim da fila. Retorna 0 se faltar memoria. */
int enviarDocumento(Fila *f, const char *arquivo, const char *estudante, int paginas) {
    No *novo = malloc(sizeof *novo);
    if (novo == NULL)
        return 0;

    strncpy(novo->dados.arquivo, arquivo, TAM_ARQUIVO - 1);
    novo->dados.arquivo[TAM_ARQUIVO - 1] = '\0';
    strncpy(novo->dados.estudante, estudante, TAM_ESTUDANTE - 1);
    novo->dados.estudante[TAM_ESTUDANTE - 1] = '\0';
    novo->dados.paginas = paginas;
    novo->proximo = NULL;

    if (filaVazia(f))
        f->inicio = novo;
    else
        f->fim->proximo = novo;
    f->fim = novo;
    f->tamanho++;
    return 1;
}

/* Imprime (remove) o proximo documento. Retorna 0 se nao houver pendentes. */
int imprimirProximo(Fila *f, Documento *saida) {
    if (filaVazia(f))
        return 0;

    No *remover = f->inicio;
    *saida = remover->dados;
    f->inicio = remover->proximo;
    if (f->inicio == NULL)
        f->fim = NULL;
    free(remover);
    f->tamanho--;
    return 1;
}

const Documento *consultarProximo(const Fila *f) {
    return filaVazia(f) ? NULL : &f->inicio->dados;
}

void exibirDocumento(const Documento *d) {
    printf("%-22s | %-16s | %3d pagina(s)\n", d->arquivo, d->estudante, d->paginas);
}

void exibirFila(const Fila *f) {
    if (filaVazia(f)) {
        printf("Nao ha documentos pendentes.\n");
        return;
    }
    for (const No *aux = f->inicio; aux != NULL; aux = aux->proximo)
        exibirDocumento(&aux->dados);
}

/* Soma as paginas de todos os documentos que ainda aguardam. */
int totalPaginasPendentes(const Fila *f) {
    int total = 0;
    for (const No *aux = f->inicio; aux != NULL; aux = aux->proximo)
        total += aux->dados.paginas;
    return total;
}

void liberarFila(Fila *f) {
    No *aux = f->inicio;
    while (aux != NULL) {
        No *proximo = aux->proximo;
        free(aux);
        aux = proximo;
    }
    f->inicio = NULL;
    f->fim = NULL;
    f->tamanho = 0;
}

int main(void) {
    Fila fila;
    Documento impresso;
    const Documento *proximo;

    filaIniciar(&fila);
    printf("=== Laboratorio: fila de impressao ===\n\n");

    printf("--- Situacao inicial ---\n");
    exibirFila(&fila);

    printf("\n--- Enviando documentos ---\n");
    enviarDocumento(&fila, "relatorio_final.pdf", "Josafa", 12);
    enviarDocumento(&fila, "lista_exercicios.pdf", "Mariana", 5);
    enviarDocumento(&fila, "tcc_capitulo1.docx", "Pedro", 30);
    enviarDocumento(&fila, "artigo.pdf", "Luiza", 8);
    printf("%d documentos na fila.\n", fila.tamanho);

    printf("\n--- Documentos aguardando ---\n");
    exibirFila(&fila);
    printf("Total de paginas pendentes: %d\n", totalPaginasPendentes(&fila));

    printf("\n--- Proximo a ser impresso ---\n");
    proximo = consultarProximo(&fila);
    if (proximo != NULL)
        exibirDocumento(proximo);

    printf("\n--- Imprimindo dois documentos ---\n");
    for (int i = 0; i < 2; i++) {
        if (imprimirProximo(&fila, &impresso)) {
            printf("Impresso: ");
            exibirDocumento(&impresso);
        }
    }
    printf("Total de paginas pendentes: %d\n", totalPaginasPendentes(&fila));

    printf("\n--- Esvaziando a fila ---\n");
    while (imprimirProximo(&fila, &impresso)) {
        printf("Impresso: ");
        exibirDocumento(&impresso);
    }
    exibirFila(&fila);
    printf("Total de paginas pendentes: %d\n", totalPaginasPendentes(&fila));
    if (!imprimirProximo(&fila, &impresso))
        printf("Nada para imprimir.\n");

    /* deixa um documento na fila para testar a liberacao final */
    enviarDocumento(&fila, "sobra.pdf", "Teste", 1);
    liberarFila(&fila);
    return 0;
}
