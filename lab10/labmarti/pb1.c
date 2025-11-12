#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100
#define INF 999999

typedef struct {
    int n, m;          // Număr de noduri și muchii
    int **cost;        // Matricea de costuri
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
    g->cost[x][y] = cost;  // Setăm costul muchiei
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

// 🔹 Algoritmul Roy-Floyd
void royFloyd(Graf *g) {
    for (int k = 1; k <= g->n; k++) {
        for (int i = 1; i <= g->n; i++) {
            for (int j = 1; j <= g->n; j++) {
                if (g->cost[i][j] > g->cost[i][k] + g->cost[k][j]) {
                    g->cost[i][j] = g->cost[i][k] + g->cost[k][j];
                }
            }
        }
    }
}

// 🔹 Afișare matrice de distanțe minime
void printDistances(Graf g) {
    printf("Matricea costurilor minime:\n");
    for (int i = 1; i <= g.n; i++) {
        for (int j = 1; j <= g.n; j++) {
            if (g.cost[i][j] == INF)
                printf("INF ");
            else
                printf("%d   ", g.cost[i][j]);
        }
        printf("\n");
    }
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
    royFloyd(&g);
    printDistances(g);

    freeGraph(&g);
    return 0;
}
