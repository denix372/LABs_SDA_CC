#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100
#define INF 999999

typedef struct {
    int n, m;    
    int **cost;    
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

// 🔹 Algoritmul Dijkstra pe matrice de adiacență
void dijkstra(Graf *g, int source) {
    int dist[MAX_NODES], viz[MAX_NODES];

    // Inițializare distanțe și vector de vizitare
    for (int i = 1; i <= g->n; i++) {
        dist[i] = INF;
        viz[i] = 0;
    }
    dist[source] = 0;

    // Parcurgem toate nodurile
    for (int i = 1; i <= g->n; i++) {
        int minNode = -1;

        for (int j = 1; j <= g->n; j++) {
            if (!viz[j] && (minNode == -1 || dist[j] < dist[minNode])) {
                minNode = j;
            }
        }

        if (minNode == -1)
            break; // Dacă nu mai sunt noduri accesibile

        viz[minNode] = 1;

        // Actualizăm distanțele vecinilor
        for (int j = 1; j <= g->n; j++) {
            if (g->cost[minNode][j] != INF && dist[minNode] + g->cost[minNode][j] < dist[j]) {
                dist[j] = dist[minNode] + g->cost[minNode][j];
            }
        }
    }

    // Afișăm distanțele minime
    printf("Distanțele minime de la nodul %d:\n", source);
    for (int i = 1; i <= g->n; i++) {
        printf("Nod %d: %d\n", i, dist[i]);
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
    dijkstra(&g, 1);  // Apelăm Dijkstra din nodul 1
    freeGraph(&g);
    return 0;
}
