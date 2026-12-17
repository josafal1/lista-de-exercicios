/*
 * Capitulo 8 - Algoritmos em grafos
 * Grafo ponderado e nao dirigido com lista de adjacencia (alocacao dinamica).
 * Busca em largura (BFS), busca em profundidade (DFS) e Dijkstra.
 */
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INFINITO INT_MAX

typedef struct Aresta {
    int destino;
    int peso;
    struct Aresta *proxima;
} Aresta;

typedef struct {
    int n;           /* vertices 0 .. n-1 */
    Aresta **adj;    /* adj[v] = arestas de v */
} Grafo;

Grafo *grafoCriar(int n) {
    Grafo *g = malloc(sizeof *g);
    if (g == NULL)
        exit(EXIT_FAILURE);
    g->n = n;
    g->adj = calloc((size_t)n, sizeof *g->adj);   /* todas as listas vazias */
    if (g->adj == NULL)
        exit(EXIT_FAILURE);
    return g;
}

static void adicionarDirigida(Grafo *g, int origem, int destino, int peso) {
    Aresta *a = malloc(sizeof *a);
    if (a == NULL)
        exit(EXIT_FAILURE);
    a->destino = destino;
    a->peso = peso;
    a->proxima = g->adj[origem];
    g->adj[origem] = a;
}

/* nao dirigido: a aresta entra nas duas listas */
void adicionarAresta(Grafo *g, int u, int v, int peso) {
    adicionarDirigida(g, u, v, peso);
    adicionarDirigida(g, v, u, peso);
}

void grafoLiberar(Grafo *g) {
    for (int v = 0; v < g->n; v++) {
        Aresta *a = g->adj[v];
        while (a != NULL) {
            Aresta *prox = a->proxima;
            free(a);
            a = prox;
        }
    }
    free(g->adj);
    free(g);
}

/* ---- Busca em largura: usa uma FILA. Visita por camadas. O(V + E) ---- */
void bfs(const Grafo *g, int inicio) {
    int *fila = malloc((size_t)g->n * sizeof *fila);
    int *visitado = calloc((size_t)g->n, sizeof *visitado);
    int ini = 0, fim = 0;

    if (fila == NULL || visitado == NULL)
        exit(EXIT_FAILURE);
    fila[fim++] = inicio;
    visitado[inicio] = 1;
    while (ini < fim) {
        int v = fila[ini++];
        printf("%d ", v);
        for (const Aresta *a = g->adj[v]; a != NULL; a = a->proxima) {
            if (!visitado[a->destino]) {
                visitado[a->destino] = 1;
                fila[fim++] = a->destino;
            }
        }
    }
    free(fila);
    free(visitado);
}

/* ---- Busca em profundidade: usa recursao (a pilha de chamadas). O(V + E) ---- */
static void dfsRec(const Grafo *g, int v, int visitado[]) {
    visitado[v] = 1;
    printf("%d ", v);
    for (const Aresta *a = g->adj[v]; a != NULL; a = a->proxima)
        if (!visitado[a->destino])
            dfsRec(g, a->destino, visitado);
}

void dfs(const Grafo *g, int inicio) {
    int *visitado = calloc((size_t)g->n, sizeof *visitado);
    if (visitado == NULL)
        exit(EXIT_FAILURE);
    dfsRec(g, inicio, visitado);
    free(visitado);
}

/* ---- Dijkstra: menor caminho a partir de uma origem (pesos >= 0).
 * Versao simples com busca linear do minimo: O(V^2). ---- */
void dijkstra(const Grafo *g, int origem, int dist[], int pai[]) {
    int *fechado = calloc((size_t)g->n, sizeof *fechado);
    if (fechado == NULL)
        exit(EXIT_FAILURE);

    for (int v = 0; v < g->n; v++) {
        dist[v] = INFINITO;
        pai[v] = -1;
    }
    dist[origem] = 0;

    for (int i = 0; i < g->n; i++) {
        int u = -1;                                  /* aberto de menor distancia */
        for (int v = 0; v < g->n; v++)
            if (!fechado[v] && dist[v] != INFINITO && (u == -1 || dist[v] < dist[u]))
                u = v;
        if (u == -1)
            break;                                   /* o resto e inalcancavel */
        fechado[u] = 1;
        for (const Aresta *a = g->adj[u]; a != NULL; a = a->proxima) {   /* relaxamento */
            if (dist[u] + a->peso < dist[a->destino]) {
                dist[a->destino] = dist[u] + a->peso;
                pai[a->destino] = u;
            }
        }
    }
    free(fechado);
}

static void imprimirCaminho(const int pai[], int v) {
    if (pai[v] != -1) {
        imprimirCaminho(pai, pai[v]);
        printf(" -> ");
    }
    printf("%d", v);
}

int main(void) {
    /* Mapa de 6 cidades (0..5) com distancias em km */
    Grafo *g = grafoCriar(6);
    adicionarAresta(g, 0, 1, 7);
    adicionarAresta(g, 0, 2, 9);
    adicionarAresta(g, 0, 5, 14);
    adicionarAresta(g, 1, 2, 10);
    adicionarAresta(g, 1, 3, 15);
    adicionarAresta(g, 2, 3, 11);
    adicionarAresta(g, 2, 5, 2);
    adicionarAresta(g, 3, 4, 6);
    adicionarAresta(g, 4, 5, 9);

    printf("BFS a partir de 0: "); bfs(g, 0); printf("\n");
    printf("DFS a partir de 0: "); dfs(g, 0); printf("\n\n");

    int dist[6], pai[6];
    dijkstra(g, 0, dist, pai);
    printf("Menores caminhos a partir do vertice 0 (Dijkstra):\n");
    for (int v = 0; v < g->n; v++) {
        printf("  ate %d: %2d km | caminho ", v, dist[v]);
        imprimirCaminho(pai, v);
        printf("\n");
    }

    grafoLiberar(g);
    return 0;
}
