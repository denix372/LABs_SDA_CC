#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 1000
#define INF 999999

typedef struct Edge {
    int src, dest, cost;
} Edge;

typedef struct Graph {
    int V, E;
    Edge *edges;
} Graph;

// 🔹 Creare graf
Graph *initGraph(int V, int E) {
    Graph *g = (Graph *)malloc(sizeof(Graph));
    g->V = V;
    g->E = E;
    g->edges = (Edge *)malloc(E * sizeof(Edge));
    return g;
}

// 🔹 Citire graf din fișier
Graph *readGraph(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Eroare la deschiderea fișierului!\n");
        return NULL;
    }

    int V, E;
    fscanf(file, "%d %d", &V, &E);
    Graph *g = initGraph(V, E);

    for (int i = 0; i < E; i++) {
        fscanf(file, "%d %d %d", &g->edges[i].src, &g->edges[i].dest, &g->edges[i].cost);
    }

    fclose(file);
    return g;
}

// 🔹 Algoritmul Bellman-Ford
void bellmanFord(Graph *g, int source) {
    int V = g->V, E = g->E;
    int dist[MAX_NODES];

    for (int i = 1; i <= V; i++)
        dist[i] = INF;
    dist[source] = 0;

    // Relaxare muchii de **V-1** ori
    for (int i = 1; i < V; i++) {
        for (int j = 0; j < E; j++) {
            int u = g->edges[j].src;
            int v = g->edges[j].dest;
            int cost = g->edges[j].cost;

            if (dist[u] != INF && dist[u] + cost < dist[v])
                dist[v] = dist[u] + cost;
        }
    }

    // Detectare ciclu negativ
    for (int j = 0; j < E; j++) {
        int u = g->edges[j].src;
        int v = g->edges[j].dest;
        int cost = g->edges[j].cost;

        if (dist[u] != INF && dist[u] + cost < dist[v]) {
            printf("Ciclu negativ detectat!\n");
            return;
        }
    }

    // Afișare rezultat
    printf("Distanțele minime de la nodul %d:\n", source);
    for (int i = 1; i <= V; i++)
        printf("Nod %d: %d\n", i, dist[i]);
}

// 🔹 Eliberare memorie
void freeGraph(Graph *g) {
    free(g->edges);
    free(g);
}

int main() {
    Graph *g = readGraph("graf.in");
    if (!g) return 1;

    bellmanFord(g, 1);
    freeGraph(g);

    return 0;
}
