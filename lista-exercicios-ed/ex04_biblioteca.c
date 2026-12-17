/*
 * Exercicio 4 - Cadastro de livros de uma biblioteca
 * Estrutura: LISTA SIMPLESMENTE ENCADEADA
 *
 * Requisito: nao permitir dois livros com o mesmo codigo identificador.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_TITULO 80
#define TAM_AUTOR 50

typedef struct {
    int codigo;
    char titulo[TAM_TITULO];
    char autor[TAM_AUTOR];
    int ano;
} Livro;

typedef struct No {
    Livro dados;
    struct No *proximo;
} No;

typedef struct {
    No *inicio;
    int tamanho;
} Lista;

void listaIniciar(Lista *l) {
    l->inicio = NULL;
    l->tamanho = 0;
}

/* Retorna o no com o codigo informado ou NULL se nao existir. */
No *pesquisarLivro(const Lista *l, int codigo) {
    for (No *aux = l->inicio; aux != NULL; aux = aux->proximo)
        if (aux->dados.codigo == codigo)
            return aux;
    return NULL;
}

/* Cria um no ja preenchido. Retorna NULL se faltar memoria. */
static No *criarNo(int codigo, const char *titulo, const char *autor, int ano) {
    No *novo = malloc(sizeof *novo);
    if (novo == NULL)
        return NULL;
    novo->dados.codigo = codigo;
    strncpy(novo->dados.titulo, titulo, TAM_TITULO - 1);
    novo->dados.titulo[TAM_TITULO - 1] = '\0';
    strncpy(novo->dados.autor, autor, TAM_AUTOR - 1);
    novo->dados.autor[TAM_AUTOR - 1] = '\0';
    novo->dados.ano = ano;
    novo->proximo = NULL;
    return novo;
}

/* Cadastra no inicio. Retorna 1 (ok), 0 (codigo repetido) ou -1 (sem memoria). */
int cadastrarInicio(Lista *l, int codigo, const char *titulo, const char *autor, int ano) {
    if (pesquisarLivro(l, codigo) != NULL)
        return 0;
    No *novo = criarNo(codigo, titulo, autor, ano);
    if (novo == NULL)
        return -1;
    novo->proximo = l->inicio;
    l->inicio = novo;
    l->tamanho++;
    return 1;
}

/* Cadastra no final. Mesmos retornos de cadastrarInicio. */
int cadastrarFim(Lista *l, int codigo, const char *titulo, const char *autor, int ano) {
    if (pesquisarLivro(l, codigo) != NULL)
        return 0;
    No *novo = criarNo(codigo, titulo, autor, ano);
    if (novo == NULL)
        return -1;
    if (l->inicio == NULL) {
        l->inicio = novo;
    } else {
        No *ultimo = l->inicio;
        while (ultimo->proximo != NULL)
            ultimo = ultimo->proximo;
        ultimo->proximo = novo;
    }
    l->tamanho++;
    return 1;
}

/* Remove pelo codigo. Retorna 1 se removeu e 0 se nao encontrou. */
int removerLivro(Lista *l, int codigo) {
    No *anterior = NULL;
    No *atual = l->inicio;

    while (atual != NULL && atual->dados.codigo != codigo) {
        anterior = atual;
        atual = atual->proximo;
    }
    if (atual == NULL)
        return 0;

    if (anterior == NULL)
        l->inicio = atual->proximo;       /* era o primeiro */
    else
        anterior->proximo = atual->proximo;
    free(atual);
    l->tamanho--;
    return 1;
}

void exibirLivro(const Livro *v) {
    printf("[%03d] %-28s | %-20s | %d\n", v->codigo, v->titulo, v->autor, v->ano);
}

void exibirLivros(const Lista *l) {
    if (l->inicio == NULL) {
        printf("(nenhum livro cadastrado)\n");
        return;
    }
    for (const No *aux = l->inicio; aux != NULL; aux = aux->proximo)
        exibirLivro(&aux->dados);
}

int quantidadeLivros(const Lista *l) {
    return l->tamanho;
}

/* Exibe os livros publicados antes do ano informado. Retorna quantos achou. */
int exibirAntesDoAno(const Lista *l, int ano) {
    int encontrados = 0;
    for (const No *aux = l->inicio; aux != NULL; aux = aux->proximo) {
        if (aux->dados.ano < ano) {
            exibirLivro(&aux->dados);
            encontrados++;
        }
    }
    if (encontrados == 0)
        printf("(nenhum livro publicado antes de %d)\n", ano);
    return encontrados;
}

void liberarLista(Lista *l) {
    No *aux = l->inicio;
    while (aux != NULL) {
        No *proximo = aux->proximo;
        free(aux);
        aux = proximo;
    }
    l->inicio = NULL;
    l->tamanho = 0;
}

int main(void) {
    Lista acervo;
    listaIniciar(&acervo);

    printf("=== Biblioteca: acervo em lista simplesmente encadeada ===\n\n");

    printf("--- Cadastros ---\n");
    cadastrarFim(&acervo, 101, "Dom Casmurro", "Machado de Assis", 1899);
    cadastrarFim(&acervo, 102, "O Cortico", "Aluisio Azevedo", 1890);
    cadastrarInicio(&acervo, 103, "Vidas Secas", "Graciliano Ramos", 1938);
    cadastrarInicio(&acervo, 104, "Capitaes da Areia", "Jorge Amado", 1937);
    cadastrarFim(&acervo, 105, "Grande Sertao: Veredas", "Guimaraes Rosa", 1956);
    printf("Livros cadastrados: %d\n", quantidadeLivros(&acervo));

    printf("\n--- Tentativa de codigo repetido ---\n");
    if (cadastrarFim(&acervo, 102, "Outro Livro", "Outro Autor", 2000) == 0)
        printf("Cadastro recusado: o codigo 102 ja existe.\n");
    if (cadastrarInicio(&acervo, 105, "Outro Livro", "Outro Autor", 2001) == 0)
        printf("Cadastro recusado: o codigo 105 ja existe.\n");
    printf("Livros cadastrados: %d\n", quantidadeLivros(&acervo));

    printf("\n--- Todos os livros (ordem da lista) ---\n");
    exibirLivros(&acervo);

    printf("\n--- Pesquisa pelo codigo ---\n");
    No *achado = pesquisarLivro(&acervo, 103);
    if (achado != NULL) {
        printf("Codigo 103 encontrado: ");
        exibirLivro(&achado->dados);
    }
    if (pesquisarLivro(&acervo, 999) == NULL)
        printf("Codigo 999 nao encontrado.\n");

    printf("\n--- Publicados antes de 1900 ---\n");
    exibirAntesDoAno(&acervo, 1900);

    printf("\n--- Remocoes (inicio, meio e inexistente) ---\n");
    printf("Remover 104 (primeiro): %s\n", removerLivro(&acervo, 104) ? "removido" : "nao encontrado");
    printf("Remover 101 (meio):     %s\n", removerLivro(&acervo, 101) ? "removido" : "nao encontrado");
    printf("Remover 105 (ultimo):   %s\n", removerLivro(&acervo, 105) ? "removido" : "nao encontrado");
    printf("Remover 999:            %s\n", removerLivro(&acervo, 999) ? "removido" : "nao encontrado");

    printf("\n--- Acervo final (%d livros) ---\n", quantidadeLivros(&acervo));
    exibirLivros(&acervo);

    liberarLista(&acervo);
    return 0;
}
