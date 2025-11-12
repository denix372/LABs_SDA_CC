#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100
#define INF 99999

typedef struct {
    int src, dest, cost;
} muchie;

typedef struct {
    int n, m;
    int **cost;
} graf;

// 🔹 Inițializare graf
graf init_graf(int n) {
    graf g;
    g.n = n;
    g.m = 0;
    g.cost = (int **)malloc((n + 1) * sizeof(int *));
    for (int i = 1; i <= n; i++) {
        g.cost[i] = (int *)malloc((n + 1) * sizeof(int));
        for (int j = 1; j <= n; j++) {
            g.cost[i][j] = (i == j) ? 0 : INF;
        }
    }
    return g;
}

// 🔹 Adăugare muchie
void insert_edge(graf *g, int x, int y, int cost) {
    g->cost[x][y] = cost;
    g->cost[y][x] = cost;  // Graful este neorientat
    g->m++;
}

int compare(const void *a, const void *b) {
    return ((muchie *)a)->cost - ((muchie *)b)->cost;
}

// 🔹 Funcții pentru Union-Find (disjoint set)
int find_parent(int parent[], int v) {
    if (parent[v] == v)
        return v;
    return find_parent(parent, parent[v]);
}

void union_sets(int parent[], int rank[], int u, int v) {
    int root_u = find_parent(parent, u);
    int root_v = find_parent(parent, v);
    
    if (rank[root_u] > rank[root_v]) {
        parent[root_v] = root_u;
    } else if (rank[root_u] < rank[root_v]) {
        parent[root_u] = root_v;
    } else {
        parent[root_v] = root_u;
        rank[root_u]++;
    }
}

// 🔹 Algoritmul lui Kruskal
void kruskal(graf *g) {
    muchie edges[MAX_NODES * MAX_NODES];
    int index = 0;

    // Construim lista de muchii
    for (int i = 1; i <= g->n; i++)
        for (int j = i + 1; j <= g->n; j++)
            if (g->cost[i][j] < INF) {
                edges[index].src = i;
                edges[index].dest = j;
                edges[index].cost = g->cost[i][j];
                index++;
            }

    // Sortăm muchiile după cost
    qsort(edges, index, sizeof(muchie), compare);

    // Inițializare Union-Find
    int parent[MAX_NODES], rank[MAX_NODES];
    for (int i = 1; i <= g->n; i++) {
        parent[i] = i;
        rank[i] = 0;
    }

    int totalCost = 0;
    printf("Arborele partial de cost minim (Kruskal):\n");

    // Selectăm muchiile pentru arborele MST
    for (int i = 0; i < index; i++) {
        int u = edges[i].src;
        int v = edges[i].dest;
        int cost = edges[i].cost;

        if (find_parent(parent, u) != find_parent(parent, v)) {
            printf("%d - %d (cost: %d)\n", u, v, cost);
            totalCost += cost;
            union_sets(parent, rank, u, v);
        }
    }

    printf("Cost total: %d\n", totalCost);
}

// 🔹 Eliberare memorie
void free_graf(graf *g) {
    for (int i = 1; i <= g->n; i++) {
        free(g->cost[i]);
    }
    free(g->cost);
}

int main() {
    int n, x, y, cost;
    scanf("%d", &n);
    graf g = init_graf(n);

    while (scanf("%d%d%d", &x, &y, &cost) == 3) {
        insert_edge(&g, x, y, cost);
    }

    kruskal(&g);
    free_graf(&g);

    return 0;
}
