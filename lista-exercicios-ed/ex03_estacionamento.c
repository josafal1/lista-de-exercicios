/*
 * Exercicio 3 - Controle de veiculos em um estacionamento
 * Estrutura: FILA DINAMICA com limite de 20 elementos
 *
 * A fila representa SOMENTE os veiculos que aguardam uma vaga.
 * Quando ela atinge 20 veiculos, novos cadastros sao impedidos.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LIMITE_FILA 20
#define TAM_PLACA 10
#define TAM_MODELO 30
#define TAM_NOME 50

typedef struct {
    char placa[TAM_PLACA];
    char modelo[TAM_MODELO];
    char proprietario[TAM_NOME];
} Veiculo;

typedef struct No {
    Veiculo dados;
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

int filaCheia(const Fila *f) {
    return f->tamanho >= LIMITE_FILA;
}

/* Registra a chegada de um veiculo.
 * Retorna 1 (ok), 0 (fila de espera cheia) ou -1 (sem memoria). */
int registrarChegada(Fila *f, const char *placa, const char *modelo, const char *proprietario) {
    if (filaCheia(f))
        return 0;

    No *novo = malloc(sizeof *novo);
    if (novo == NULL)
        return -1;

    strncpy(novo->dados.placa, placa, TAM_PLACA - 1);
    novo->dados.placa[TAM_PLACA - 1] = '\0';
    strncpy(novo->dados.modelo, modelo, TAM_MODELO - 1);
    novo->dados.modelo[TAM_MODELO - 1] = '\0';
    strncpy(novo->dados.proprietario, proprietario, TAM_NOME - 1);
    novo->dados.proprietario[TAM_NOME - 1] = '\0';
    novo->proximo = NULL;

    if (filaVazia(f))
        f->inicio = novo;
    else
        f->fim->proximo = novo;
    f->fim = novo;
    f->tamanho++;
    return 1;
}

/* Autoriza a entrada do proximo veiculo, removendo-o da fila de espera. */
int autorizarEntrada(Fila *f, Veiculo *saida) {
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

const Veiculo *consultarProximo(const Fila *f) {
    return filaVazia(f) ? NULL : &f->inicio->dados;
}

void exibirVeiculo(const Veiculo *v) {
    printf("%-8s | %-14s | %s\n", v->placa, v->modelo, v->proprietario);
}

void exibirFila(const Fila *f) {
    if (filaVazia(f)) {
        printf("(nenhum veiculo aguardando)\n");
        return;
    }
    int posicao = 1;
    for (const No *aux = f->inicio; aux != NULL; aux = aux->proximo) {
        printf("%2d. ", posicao++);
        exibirVeiculo(&aux->dados);
    }
}

int quantidadeAguardando(const Fila *f) {
    return f->tamanho;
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
    Veiculo entrou;
    char placa[TAM_PLACA];
    char dono[TAM_NOME];

    filaIniciar(&fila);
    printf("=== Estacionamento: fila de espera (limite %d) ===\n\n", LIMITE_FILA);

    printf("--- Chegada de 22 veiculos (a fila aceita ate %d) ---\n", LIMITE_FILA);
    for (int i = 1; i <= 22; i++) {
        snprintf(placa, sizeof placa, "ABC-%04d", i);
        snprintf(dono, sizeof dono, "Proprietario %d", i);
        int r = registrarChegada(&fila, placa, "Modelo X", dono);
        if (r == 1)
            continue;
        printf("Veiculo %s recusado: ", placa);
        printf(r == 0 ? "fila de espera cheia.\n" : "sem memoria.\n");
    }
    printf("Aguardando: %d\n", quantidadeAguardando(&fila));

    printf("\n--- Proximo veiculo que podera entrar ---\n");
    const Veiculo *proximo = consultarProximo(&fila);
    if (proximo != NULL)
        exibirVeiculo(proximo);

    printf("\n--- Autorizando a entrada de 3 veiculos ---\n");
    for (int i = 0; i < 3; i++) {
        if (autorizarEntrada(&fila, &entrou)) {
            printf("Entrou: ");
            exibirVeiculo(&entrou);
        }
    }
    printf("Aguardando: %d\n", quantidadeAguardando(&fila));

    printf("\n--- Com vagas na fila, um novo cadastro volta a ser aceito ---\n");
    if (registrarChegada(&fila, "XYZ-9999", "Fusca", "Nova Pessoa") == 1)
        printf("Veiculo XYZ-9999 cadastrado. Aguardando: %d\n", quantidadeAguardando(&fila));

    printf("\n--- Veiculos aguardando entrada ---\n");
    exibirFila(&fila);

    liberarFila(&fila);
    printf("\nMemoria liberada.\n");
    return 0;
}
