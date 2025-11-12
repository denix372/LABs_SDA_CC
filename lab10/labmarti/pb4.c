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
int bellmanFord(Graph *g, int source, int *dist) {
    int V = g->V, E = g->E;

    for (int i = 0; i <= V; i++)
        dist[i] = INF;

    dist[source] = 0;

    for (int i = 1; i < V; i++) {
        for (int j = 0; j < E; j++) {
            int u = g->edges[j].src;
            int v = g->edges[j].dest;
            int cost = g->edges[j].cost;

            if (dist[u] != INF && dist[u] + cost < dist[v])
                dist[v] = dist[u] + cost;
        }
    }

    for (int j = 0; j < E; j++) {
        int u = g->edges[j].src;
        int v = g->edges[j].dest;
        int cost = g->edges[j].cost;

        if (dist[u] != INF && dist[u] + cost < dist[v]) {
            printf("Ciclu negativ detectat!\n");
            return 0;
        }
    }

    return 1;
}

// 🔹 Algoritmul Dijkstra
void dijkstra(Graph *g, int source, int *dist) {
    int V = g->V;
    int viz[MAX_NODES] = {0};

    for (int i = 1; i <= V; i++)
        dist[i] = INF;

    dist[source] = 0;

    for (int i = 1; i <= V; i++) {
        int minNode = -1;

        for (int j = 1; j <= V; j++) {
            if (!viz[j] && (minNode == -1 || dist[j] < dist[minNode])) {
                minNode = j;
            }
        }

        if (minNode == -1) break;

        viz[minNode] = 1;

        for (int j = 0; j < g->E; j++) {
            int u = g->edges[j].src;
            int v = g->edges[j].dest;
            int cost = g->edges[j].cost;

            if (u == minNode && dist[u] + cost < dist[v]) {
                dist[v] = dist[u] + cost;
            }
        }
    }
}

// 🔹 Algoritmul Johnson
void johnson(Graph *g) {
    int V = g->V, E = g->E;
    int dist[MAX_NODES];

    Graph *g_ext = initGraph(V + 1, E + V);

    for (int i = 0; i < E; i++)
        g_ext->edges[i] = g->edges[i];

    for (int i = 1; i <= V; i++) {
        g_ext->edges[E + i - 1].src = V + 1;
        g_ext->edges[E + i - 1].dest = i;
        g_ext->edges[E + i - 1].cost = 0;
    }

    if (!bellmanFord(g_ext, V + 1, dist)) {
        free(g_ext->edges);
        free(g_ext);
        return;
    }

    for (int i = 0; i < E; i++) {
        int u = g->edges[i].src;
        int v = g->edges[i].dest;
        g->edges[i].cost += dist[u] - dist[v];
    }

    for (int i = 1; i <= V; i++) {
        int d[MAX_NODES];
        dijkstra(g, i, d);

        printf("Distanțele minime de la nodul %d:\n", i);
        for (int j = 1; j <= V; j++)
            printf("Nod %d: %d\n", j, d[j] + dist[j] - dist[i]);
    }

    free(g_ext->edges);
    free(g_ext);
}

// 🔹 Eliberare memorie
void freeGraph(Graph *g) {
    free(g->edges);
    free(g);
}

int main() {
    Graph *g = readGraph("graf.in");
    if (!g) return 1;

    johnson(g);
    freeGraph(g);

    return 0;
}
