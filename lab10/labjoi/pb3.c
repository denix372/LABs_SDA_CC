#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_NODES 100
#define INF 999999

typedef struct {
    int n, m;
    int **cost;  // Matricea de costuri
} Graf;

// 🔹 Inițializare graf
Graf initGraph(int n) {
    Graf g;
    g.n = n;
    g.m = 0;
    g.cost = (int **)malloc((n + 1) * sizeof(int *));
    for (int i = 1; i <= n; i++) {
        g.cost[i] = (int *)malloc((n + 1) * sizeof(int));
        for (int j = 1; j <= n; j++) {
            g.cost[i][j] = (i == j) ? 0 : INF; // Inițializare cu infinit
        }
    }
    return g;
}

// 🔹 Adăugare muchie cu cost
void addEdge(Graf *g, int x, int y, int cost) {
    g->cost[x][y] = cost;
    g->cost[y][x] = cost;  // Graf neorientat
}

// 🔹 Algoritmul lui Prim
void prim(Graf *g) {
    int parent[MAX_NODES];  // Vector de părinți
    int key[MAX_NODES];     // Cost minim pentru fiecare nod
    int inMST[MAX_NODES];   // Noduri incluse în MST

    for (int i = 1; i <= g->n; i++) {
        key[i] = INF;
        inMST[i] = 0;
    }

    key[1] = 0;  // Începem din nodul 1
    parent[1] = -1;

    for (int count = 1; count < g->n; count++) {
        int minKey = INF, minIndex;

        for (int v = 1; v <= g->n; v++) {
            if (!inMST[v] && key[v] < minKey) {
                minKey = key[v];
                minIndex = v;
            }
        }

        inMST[minIndex] = 1;

        for (int v = 1; v <= g->n; v++) {
            if (g->cost[minIndex][v] && !inMST[v] && g->cost[minIndex][v] < key[v]) {
                parent[v] = minIndex;
                key[v] = g->cost[minIndex][v];
            }
        }
    }

    printf("Muchiile din arborele de acoperire minim:\n");
    for (int i = 2; i <= g->n; i++) {
        printf("%d - %d (cost: %d)\n", parent[i], i, g->cost[i][parent[i]]);
    }
}

// 🔹 Citire graf din fișier
Graf readGraph(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Eroare la deschiderea fișierului!\n");
        exit(1);
    }

    int n, m;
    fscanf(file, "%d %d", &n, &m);
    Graf g = initGraph(n);

    for (int i = 0; i < m; i++) {
        int x, y, cost;
        fscanf(file, "%d %d %d", &x, &y, &cost);
        addEdge(&g, x, y, cost);
    }

    fclose(file);
    return g;
}

// 🔹 Eliberare memorie
void freeGraph(Graf *g) {
    for (int i = 1; i <= g->n; i++) {
        free(g->cost[i]);
    }
    free(g->cost);
}

int main() {
    Graf g = readGraph("graf.in");
    prim(&g);
    freeGraph(&g);
    return 0;
}
