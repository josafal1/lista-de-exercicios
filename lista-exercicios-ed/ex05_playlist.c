/*
 * Exercicio 5 - Lista de reproducao musical
 * Estrutura: LISTA DUPLAMENTE ENCADEADA
 *
 * Cada no aponta para o anterior e para o proximo. A navegacao entre as
 * musicas (avancar/retornar) usa esses dois ponteiros a partir da musica
 * atual (tocando).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_TITULO 60
#define TAM_ARTISTA 40

typedef struct {
    char titulo[TAM_TITULO];
    char artista[TAM_ARTISTA];
    int duracao;                /* em segundos */
} Musica;

typedef struct No {
    Musica dados;
    struct No *anterior;
    struct No *proximo;
} No;

typedef struct {
    No *inicio;
    No *fim;
    No *atual;                  /* musica selecionada na navegacao */
    int tamanho;
} Playlist;

void playlistIniciar(Playlist *p) {
    p->inicio = NULL;
    p->fim = NULL;
    p->atual = NULL;
    p->tamanho = 0;
}

static No *criarNo(const char *titulo, const char *artista, int duracao) {
    No *novo = malloc(sizeof *novo);
    if (novo == NULL)
        return NULL;
    strncpy(novo->dados.titulo, titulo, TAM_TITULO - 1);
    novo->dados.titulo[TAM_TITULO - 1] = '\0';
    strncpy(novo->dados.artista, artista, TAM_ARTISTA - 1);
    novo->dados.artista[TAM_ARTISTA - 1] = '\0';
    novo->dados.duracao = duracao;
    novo->anterior = NULL;
    novo->proximo = NULL;
    return novo;
}

/* Adiciona no inicio. Retorna 1 se deu certo e 0 se faltou memoria. */
int adicionarInicio(Playlist *p, const char *titulo, const char *artista, int duracao) {
    No *novo = criarNo(titulo, artista, duracao);
    if (novo == NULL)
        return 0;

    novo->proximo = p->inicio;
    if (p->inicio != NULL)
        p->inicio->anterior = novo;
    else
        p->fim = novo;              /* lista estava vazia */
    p->inicio = novo;

    if (p->atual == NULL)
        p->atual = novo;
    p->tamanho++;
    return 1;
}

/* Adiciona no final. Retorna 1 se deu certo e 0 se faltou memoria. */
int adicionarFim(Playlist *p, const char *titulo, const char *artista, int duracao) {
    No *novo = criarNo(titulo, artista, duracao);
    if (novo == NULL)
        return 0;

    novo->anterior = p->fim;
    if (p->fim != NULL)
        p->fim->proximo = novo;
    else
        p->inicio = novo;           /* lista estava vazia */
    p->fim = novo;

    if (p->atual == NULL)
        p->atual = novo;
    p->tamanho++;
    return 1;
}

/* Remove a primeira musica com o titulo informado. */
int removerMusica(Playlist *p, const char *titulo) {
    No *alvo = p->inicio;
    while (alvo != NULL && strcmp(alvo->dados.titulo, titulo) != 0)
        alvo = alvo->proximo;
    if (alvo == NULL)
        return 0;

    /* se estava tocando, a selecao passa para a vizinha */
    if (p->atual == alvo)
        p->atual = (alvo->proximo != NULL) ? alvo->proximo : alvo->anterior;

    if (alvo->anterior != NULL)
        alvo->anterior->proximo = alvo->proximo;
    else
        p->inicio = alvo->proximo;

    if (alvo->proximo != NULL)
        alvo->proximo->anterior = alvo->anterior;
    else
        p->fim = alvo->anterior;

    free(alvo);
    p->tamanho--;
    return 1;
}

void formatarDuracao(int segundos, char *saida, size_t tam) {
    snprintf(saida, tam, "%d:%02d", segundos / 60, segundos % 60);
}

void exibirMusica(const Musica *m) {
    char tempo[16];
    formatarDuracao(m->duracao, tempo, sizeof tempo);
    printf("%-22s | %-16s | %s (%d s)\n", m->titulo, m->artista, tempo, m->duracao);
}

void exibirOrdem(const Playlist *p) {
    if (p->inicio == NULL) {
        printf("(playlist vazia)\n");
        return;
    }
    for (const No *aux = p->inicio; aux != NULL; aux = aux->proximo) {
        printf("%c ", aux == p->atual ? '>' : ' ');
        exibirMusica(&aux->dados);
    }
}

void exibirInversa(const Playlist *p) {
    if (p->fim == NULL) {
        printf("(playlist vazia)\n");
        return;
    }
    for (const No *aux = p->fim; aux != NULL; aux = aux->anterior) {
        printf("%c ", aux == p->atual ? '>' : ' ');
        exibirMusica(&aux->dados);
    }
}

/* Move a selecao para a proxima musica. Retorna 0 se ja estava na ultima. */
int avancar(Playlist *p) {
    if (p->atual == NULL || p->atual->proximo == NULL)
        return 0;
    p->atual = p->atual->proximo;
    return 1;
}

/* Move a selecao para a musica anterior. Retorna 0 se ja estava na primeira. */
int retornar(Playlist *p) {
    if (p->atual == NULL || p->atual->anterior == NULL)
        return 0;
    p->atual = p->atual->anterior;
    return 1;
}

int duracaoTotal(const Playlist *p) {
    int total = 0;
    for (const No *aux = p->inicio; aux != NULL; aux = aux->proximo)
        total += aux->dados.duracao;
    return total;
}

void liberarPlaylist(Playlist *p) {
    No *aux = p->inicio;
    while (aux != NULL) {
        No *proximo = aux->proximo;
        free(aux);
        aux = proximo;
    }
    playlistIniciar(p);
}

static void mostrarAtual(const Playlist *p) {
    if (p->atual != NULL) {
        printf("Tocando agora: ");
        exibirMusica(&p->atual->dados);
    }
}

int main(void) {
    Playlist lista;
    char tempo[16];

    playlistIniciar(&lista);
    printf("=== Playlist: lista duplamente encadeada ===\n\n");

    printf("--- Adicionando musicas ---\n");
    adicionarFim(&lista, "Aquarela", "Toquinho", 255);
    adicionarFim(&lista, "Garota de Ipanema", "Tom Jobim", 180);
    adicionarFim(&lista, "Asa Branca", "Luiz Gonzaga", 200);
    adicionarInicio(&lista, "Trem das Onze", "Adoniran Barbosa", 150);
    adicionarInicio(&lista, "Epitafio", "Titas", 210);
    printf("%d musicas na lista.\n", lista.tamanho);

    printf("\n--- Ordem de cadastro na lista (> = musica atual) ---\n");
    exibirOrdem(&lista);

    printf("\n--- Ordem inversa ---\n");
    exibirInversa(&lista);

    printf("\n--- Navegacao com os ponteiros proximo e anterior ---\n");
    mostrarAtual(&lista);
    for (int i = 0; i < 2; i++) {
        avancar(&lista);
        printf("Avancar -> ");
        mostrarAtual(&lista);
    }
    retornar(&lista);
    printf("Retornar -> ");
    mostrarAtual(&lista);

    printf("\n--- Limites da lista ---\n");
    while (avancar(&lista))
        ;
    mostrarAtual(&lista);
    if (!avancar(&lista))
        printf("Ja esta na ultima musica: nao ha proxima.\n");
    while (retornar(&lista))
        ;
    if (!retornar(&lista))
        printf("Ja esta na primeira musica: nao ha anterior.\n");

    printf("\n--- Duracao total ---\n");
    formatarDuracao(duracaoTotal(&lista), tempo, sizeof tempo);
    printf("%d segundos (%s)\n", duracaoTotal(&lista), tempo);

    printf("\n--- Remocoes por titulo (fim, inicio, meio, inexistente) ---\n");
    printf("Remover 'Asa Branca':     %s\n", removerMusica(&lista, "Asa Branca") ? "removida" : "nao encontrada");
    printf("Remover 'Epitafio':       %s\n", removerMusica(&lista, "Epitafio") ? "removida" : "nao encontrada");
    printf("Remover 'Aquarela':       %s\n", removerMusica(&lista, "Aquarela") ? "removida" : "nao encontrada");
    printf("Remover 'Nao Existe':     %s\n", removerMusica(&lista, "Nao Existe") ? "removida" : "nao encontrada");

    printf("\n--- Lista final (%d musicas) ---\n", lista.tamanho);
    exibirOrdem(&lista);
    formatarDuracao(duracaoTotal(&lista), tempo, sizeof tempo);
    printf("Duracao total: %d segundos (%s)\n", duracaoTotal(&lista), tempo);

    liberarPlaylist(&lista);
    return 0;
}
