#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100
#define INF 999999

typedef struct {
    int n, m;    
    int **cost;    
} Graf;

typedef struct {
    int size;
    int nodes[MAX_NODES];
    int dist[MAX_NODES];
    int poz[MAX_NODES];
} Heap;

Heap initHeap() {
    Heap h;
    h.size = 0;
    for (int i = 0; i < MAX_NODES; i++) {
        h.poz[i] = -1;
    }
    return h;
}

void insert(Heap *h, int node, int dist[]) {
    h->size++;
    h->nodes[h->size] = node;
    h->dist[node] = dist[node];
    h->poz[node] = h->size;

    int i = h->size;
    while (i > 1 && h->dist[h->nodes[i]] < h->dist[h->nodes[i / 2]]) {
        int temp = h->nodes[i];
        h->nodes[i] = h->nodes[i / 2];
        h->nodes[i / 2] = temp;
        h->poz[h->nodes[i]] = i;
        h->poz[h->nodes[i / 2]] = i / 2;
        i /= 2;
    }
}

int removeMin(Heap *h) {
    int minNode = h->nodes[1];
    h->nodes[1] = h->nodes[h->size];
    h->poz[h->nodes[1]] = 1;
    h->size--;

    int i = 1;
    while (2 * i <= h->size) {
        int j = 2 * i;
        if (j + 1 <= h->size && h->dist[h->nodes[j + 1]] < h->dist[h->nodes[j]]) {
            j++;
        }
        if (h->dist[h->nodes[i]] <= h->dist[h->nodes[j]]) {
            break;
        }
        int temp = h->nodes[i];
        h->nodes[i] = h->nodes[j];
        h->nodes[j] = temp;
        h->poz[h->nodes[i]] = i;
        h->poz[h->nodes[j]] = j;
        i = j;
    }
    return minNode;
}

void update(Heap *h, int node, int dist[]) {
    int i = h->poz[node];
    while (i > 1 && h->dist[h->nodes[i]] < h->dist[h->nodes[i / 2]]) {
        int temp = h->nodes[i];
        h->nodes[i] = h->nodes[i / 2];
        h->nodes[i / 2] = temp;
        h->poz[h->nodes[i]] = i;
        h->poz[h->nodes[i / 2]] = i / 2;
        i /= 2;
    }
}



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

void dijkstra(Graf *g, int source) {
    int dist[MAX_NODES], poz[MAX_NODES];
    Heap h = initHeap();

    for (int i = 1; i <= g->n; i++) {
        dist[i] = INF;
        poz[i] = -1;
    }
    dist[source] = 0;
    poz[source] = h.size + 1;
    insert(&h, source, dist);

    while (h.size > 0) {
        int minNode = removeMin(&h);

        for (int j = 1; j <= g->n; j++) {
            if (g->cost[minNode][j] != INF && dist[minNode] + g->cost[minNode][j] < dist[j]) {
                dist[j] = dist[minNode] + g->cost[minNode][j];

                if (poz[j] == -1) {
                    poz[j] = h.size + 1;
                    insert(&h, j, dist);
                } else {
                    update(&h, j, dist);
                }
            }
        }
    }

    printf("Distanțele minime de la nodul %d:\n", source);
    for (int i = 1; i <= g->n; i++) {
        printf("Nod %d: %d\n", i, dist[i]);
    }
}


void freeGraph(Graf *g) {
    for (int i = 1; i <= g->n; i++) {
        free(g->cost[i]);
    }
    free(g->cost);
}

int main() {
    Graf g = readGraph("graf.in");
    dijkstra(&g, 1);
    freeGraph(&g);
    return 0;
}
