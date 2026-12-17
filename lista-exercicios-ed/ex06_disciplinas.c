/*
 * Exercicio 6 - Controle de disciplinas cursadas
 * Estrutura: LISTA SIMPLESMENTE ENCADEADA (uma lista por estudante)
 *
 * Requisito: uma disciplina nao pode ser adicionada duas vezes
 * a lista do mesmo estudante.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_CODIGO 12
#define TAM_NOME 60
#define TAM_ESTUDANTE 50
#define NOTA_APROVACAO 7.0f

typedef struct {
    char codigo[TAM_CODIGO];
    char nome[TAM_NOME];
    int cargaHoraria;
    float notaFinal;
} Disciplina;

typedef struct No {
    Disciplina dados;
    struct No *proximo;
} No;

/* Cada estudante tem a sua propria lista de disciplinas. */
typedef struct {
    char nome[TAM_ESTUDANTE];
    No *inicio;
    int quantidade;
} Estudante;

void estudanteIniciar(Estudante *e, const char *nome) {
    strncpy(e->nome, nome, TAM_ESTUDANTE - 1);
    e->nome[TAM_ESTUDANTE - 1] = '\0';
    e->inicio = NULL;
    e->quantidade = 0;
}

/* Retorna o no da disciplina com o codigo informado ou NULL. */
No *pesquisarDisciplina(const Estudante *e, const char *codigo) {
    for (No *aux = e->inicio; aux != NULL; aux = aux->proximo)
        if (strcmp(aux->dados.codigo, codigo) == 0)
            return aux;
    return NULL;
}

/* Adiciona no fim da lista. Retorna 1 (ok), 0 (ja matriculado) ou -1 (sem memoria). */
int adicionarDisciplina(Estudante *e, const char *codigo, const char *nome,
                        int cargaHoraria, float notaFinal) {
    if (pesquisarDisciplina(e, codigo) != NULL)
        return 0;

    No *novo = malloc(sizeof *novo);
    if (novo == NULL)
        return -1;
    strncpy(novo->dados.codigo, codigo, TAM_CODIGO - 1);
    novo->dados.codigo[TAM_CODIGO - 1] = '\0';
    strncpy(novo->dados.nome, nome, TAM_NOME - 1);
    novo->dados.nome[TAM_NOME - 1] = '\0';
    novo->dados.cargaHoraria = cargaHoraria;
    novo->dados.notaFinal = notaFinal;
    novo->proximo = NULL;

    if (e->inicio == NULL) {
        e->inicio = novo;
    } else {
        No *ultimo = e->inicio;
        while (ultimo->proximo != NULL)
            ultimo = ultimo->proximo;
        ultimo->proximo = novo;
    }
    e->quantidade++;
    return 1;
}

int removerDisciplina(Estudante *e, const char *codigo) {
    No *anterior = NULL;
    No *atual = e->inicio;

    while (atual != NULL && strcmp(atual->dados.codigo, codigo) != 0) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL)
        return 0;

    if (anterior == NULL)
        e->inicio = atual->proximo;
    else
        anterior->proximo = atual->proximo;
    free(atual);
    e->quantidade--;
    return 1;
}

int atualizarNota(Estudante *e, const char *codigo, float novaNota) {
    No *alvo = pesquisarDisciplina(e, codigo);
    if (alvo == NULL)
        return 0;
    alvo->dados.notaFinal = novaNota;
    return 1;
}

void exibirDisciplina(const Disciplina *d) {
    printf("%-8s | %-28s | %3d h | nota %4.1f\n",
           d->codigo, d->nome, d->cargaHoraria, d->notaFinal);
}

void exibirDisciplinas(const Estudante *e) {
    if (e->inicio == NULL) {
        printf("(nenhuma disciplina matriculada)\n");
        return;
    }
    for (const No *aux = e->inicio; aux != NULL; aux = aux->proximo)
        exibirDisciplina(&aux->dados);
}

int cargaHorariaTotal(const Estudante *e) {
    int total = 0;
    for (const No *aux = e->inicio; aux != NULL; aux = aux->proximo)
        total += aux->dados.cargaHoraria;
    return total;
}

/* Exibe apenas as aprovadas (nota >= 7,0). Retorna quantas sao. */
int exibirAprovadas(const Estudante *e) {
    int aprovadas = 0;
    for (const No *aux = e->inicio; aux != NULL; aux = aux->proximo) {
        if (aux->dados.notaFinal >= NOTA_APROVACAO) {
            exibirDisciplina(&aux->dados);
            aprovadas++;
        }
    }
    if (aprovadas == 0)
        printf("(nenhuma aprovacao)\n");
    return aprovadas;
}

int quantidadeDisciplinas(const Estudante *e) {
    return e->quantidade;
}

void estudanteLiberar(Estudante *e) {
    No *aux = e->inicio;
    while (aux != NULL) {
        No *proximo = aux->proximo;
        free(aux);
        aux = proximo;
    }
    e->inicio = NULL;
    e->quantidade = 0;
}

int main(void) {
    Estudante ana, bruno;

    estudanteIniciar(&ana, "Ana Costa");
    estudanteIniciar(&bruno, "Bruno Dias");
    printf("=== Disciplinas cursadas: uma lista por estudante ===\n\n");

    printf("--- Matriculas de %s ---\n", ana.nome);
    adicionarDisciplina(&ana, "ED01", "Estrutura de Dados", 80, 8.5f);
    adicionarDisciplina(&ana, "BD01", "Banco de Dados", 60, 6.0f);
    adicionarDisciplina(&ana, "ES01", "Engenharia de Software", 60, 7.0f);
    adicionarDisciplina(&ana, "RC01", "Redes de Computadores", 40, 5.5f);
    printf("Disciplinas: %d\n", quantidadeDisciplinas(&ana));

    printf("\n--- Disciplina repetida para a mesma estudante ---\n");
    if (adicionarDisciplina(&ana, "ED01", "Estrutura de Dados", 80, 0.0f) == 0)
        printf("Recusado: %s ja esta matriculada em ED01.\n", ana.nome);

    printf("\n--- A mesma disciplina em OUTRO estudante e permitida ---\n");
    if (adicionarDisciplina(&bruno, "ED01", "Estrutura de Dados", 80, 9.0f) == 1)
        printf("%s matriculado em ED01. Disciplinas: %d\n", bruno.nome, quantidadeDisciplinas(&bruno));

    printf("\n--- Todas as disciplinas de %s ---\n", ana.nome);
    exibirDisciplinas(&ana);
    printf("Carga horaria total: %d h\n", cargaHorariaTotal(&ana));

    printf("\n--- Pesquisa pelo codigo ---\n");
    No *achada = pesquisarDisciplina(&ana, "BD01");
    if (achada != NULL) {
        printf("Encontrada: ");
        exibirDisciplina(&achada->dados);
    }
    if (pesquisarDisciplina(&ana, "XX99") == NULL)
        printf("XX99 nao encontrada.\n");

    printf("\n--- Aprovadas (nota >= 7,0) antes da atualizacao ---\n");
    exibirAprovadas(&ana);

    printf("\n--- Atualizando a nota de BD01 de 6,0 para 7,5 ---\n");
    if (atualizarNota(&ana, "BD01", 7.5f))
        printf("Nota atualizada.\n");
    exibirAprovadas(&ana);

    printf("\n--- Removendo RC01 ---\n");
    printf("%s\n", removerDisciplina(&ana, "RC01") ? "Removida." : "Nao encontrada.");
    printf("Disciplinas: %d | Carga horaria total: %d h\n",
           quantidadeDisciplinas(&ana), cargaHorariaTotal(&ana));
    exibirDisciplinas(&ana);

    estudanteLiberar(&ana);
    estudanteLiberar(&bruno);
    return 0;
}
