/*
 * Exercicio 1 - Atendimento em uma clinica medica
 * Estrutura: FILA DINAMICA (lista encadeada com ponteiros para inicio e fim)
 *
 * A fila segue a regra FIFO: o primeiro paciente que chega e o primeiro
 * a ser atendido. Inserir no fim e remover do inicio custam O(1).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_NOME 50

typedef struct {
    int senha;
    char nome[TAM_NOME];
    int idade;
} Paciente;

typedef struct No {
    Paciente dados;
    struct No *proximo;
} No;

typedef struct {
    No *inicio;        /* proximo a ser atendido */
    No *fim;           /* ultimo que chegou */
    int tamanho;       /* pacientes aguardando */
    int proximaSenha;  /* gera as senhas sequenciais */
} Fila;

void filaIniciar(Fila *f) {
    f->inicio = NULL;
    f->fim = NULL;
    f->tamanho = 0;
    f->proximaSenha = 1;
}

int filaVazia(const Fila *f) {
    return f->inicio == NULL;
}

/* Registra a chegada: gera a senha e coloca o paciente no fim da fila.
 * Retorna a senha gerada ou 0 se faltar memoria. */
int registrarChegada(Fila *f, const char *nome, int idade) {
    No *novo = malloc(sizeof *novo);
    if (novo == NULL)
        return 0;

    novo->dados.senha = f->proximaSenha++;
    strncpy(novo->dados.nome, nome, TAM_NOME - 1);
    novo->dados.nome[TAM_NOME - 1] = '\0';
    novo->dados.idade = idade;
    novo->proximo = NULL;

    if (filaVazia(f))
        f->inicio = novo;
    else
        f->fim->proximo = novo;
    f->fim = novo;
    f->tamanho++;
    return novo->dados.senha;
}

/* Remove o primeiro da fila e copia seus dados em *saida.
 * Retorna 0 se a fila estiver vazia. */
int chamarProximo(Fila *f, Paciente *saida) {
    if (filaVazia(f))
        return 0;

    No *remover = f->inicio;
    *saida = remover->dados;
    f->inicio = remover->proximo;
    if (f->inicio == NULL)
        f->fim = NULL;          /* a fila ficou vazia */
    free(remover);
    f->tamanho--;
    return 1;
}

/* Consulta o proximo paciente sem remove-lo (NULL se nao houver). */
const Paciente *consultarProximo(const Fila *f) {
    return filaVazia(f) ? NULL : &f->inicio->dados;
}

void exibirPaciente(const Paciente *p) {
    printf("Senha %03d | %-20s | %d anos\n", p->senha, p->nome, p->idade);
}

void exibirFila(const Fila *f) {
    if (filaVazia(f)) {
        printf("(nenhum paciente aguardando)\n");
        return;
    }
    for (const No *aux = f->inicio; aux != NULL; aux = aux->proximo)
        exibirPaciente(&aux->dados);
}

int quantidadeAguardando(const Fila *f) {
    return f->tamanho;
}

/* Encerra o sistema: libera todos os nos que ainda estao na fila. */
void encerrarSistema(Fila *f) {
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
    Paciente atendido;
    const Paciente *proximo;

    filaIniciar(&fila);
    printf("=== Clinica medica: fila de atendimento ===\n\n");

    printf("--- Chegada de pacientes ---\n");
    int s1 = registrarChegada(&fila, "Maria Souza", 34);
    int s2 = registrarChegada(&fila, "Joao Pereira", 67);
    int s3 = registrarChegada(&fila, "Ana Lima", 8);
    int s4 = registrarChegada(&fila, "Carlos Nunes", 45);
    printf("Senhas geradas: %d, %d, %d, %d\n", s1, s2, s3, s4);

    printf("\n--- Pacientes aguardando (%d) ---\n", quantidadeAguardando(&fila));
    exibirFila(&fila);

    printf("\n--- Consultar o proximo (sem remover) ---\n");
    proximo = consultarProximo(&fila);
    if (proximo != NULL)
        exibirPaciente(proximo);
    printf("Aguardando: %d\n", quantidadeAguardando(&fila));

    printf("\n--- Chamar dois pacientes ---\n");
    for (int i = 0; i < 2; i++) {
        if (chamarProximo(&fila, &atendido)) {
            printf("Chamando: ");
            exibirPaciente(&atendido);
        }
    }

    printf("\n--- Nova chegada (a senha continua sequencial) ---\n");
    printf("Senha gerada: %d\n", registrarChegada(&fila, "Beatriz Alves", 29));

    printf("\n--- Fila atual (%d aguardando) ---\n", quantidadeAguardando(&fila));
    exibirFila(&fila);

    printf("\n--- Esvaziando a fila ---\n");
    while (chamarProximo(&fila, &atendido)) {
        printf("Chamando: ");
        exibirPaciente(&atendido);
    }
    if (!chamarProximo(&fila, &atendido))
        printf("Nao ha pacientes aguardando.\n");

    printf("\n--- Encerrando o sistema ---\n");
    registrarChegada(&fila, "Paciente de teste", 50);   /* sobra um no */
    encerrarSistema(&fila);
    printf("Memoria liberada. Aguardando: %d\n", quantidadeAguardando(&fila));
    return 0;
}
