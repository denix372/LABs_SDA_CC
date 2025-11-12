#include <stdio.h>
#include <stdlib.h>

#define MAX 100
#define INF 99999

// Structură pentru muchii
typedef struct {
    int u, v, cost;
} Edge;

// Structură pentru liste de adiacență
typedef struct nod {
    int val, cost;
    struct nod *next;
} Nod, *PNod;

// Structură pentru graf
typedef struct {
    int n, m;  // Număr de noduri și muchii
    Edge edges[MAX];  // Vector de muchii
    PNod a[MAX];  // Listele de adiacență
} Graf;

// Structură pentru mulțimi disjuncte
typedef struct {
    int parent[MAX];
} DisjointSet;

// Funcția **union-find()** pentru verificare și unire
int unionFind(DisjointSet *ds, int x, int y, int doit) {
    int i = x, j = y;
    while (ds->parent[i] > 0) i = ds->parent[i];
    while (ds->parent[j] > 0) j = ds->parent[j];

    if ((doit != 0) && (i != j)) ds->parent[j] = i;

    return (i != j);
}

// Inițializare graf
Graf initGraph(int n) {
    Graf g;
    g.n = n;
    g.m = 0;
    for (int i = 1; i <= n; i++)
        g.a[i] = NULL;
    return g;
}

// Inserare muchie în lista de muchii
Graf insertEdge(Graf g, int x, int y, int c) {
    g.edges[g.m].u = x;
    g.edges[g.m].v = y;
    g.edges[g.m].cost = c;
    g.m++;

    PNod nou = (PNod)malloc(sizeof(Nod));
    nou->val = y;
    nou->cost = c;
    nou->next = g.a[x];
    g.a[x] = nou;

    nou = (PNod)malloc(sizeof(Nod));
    nou->val = x;
    nou->cost = c;
    nou->next = g.a[y];
    g.a[y] = nou;

    return g;
}

// Funcție de comparare pentru sortare
int compare(const void* a, const void* b) {
    return ((Edge*)a)->cost - ((Edge*)b)->cost;
}

// Algoritmul Kruskal
void kruskal(Graf g) {
    DisjointSet ds;
    for (int i = 1; i <= g.n; i++)
        ds.parent[i] = -1;  // Inițializăm fiecare nod ca rădăcină

    qsort(g.edges, g.m, sizeof(Edge), compare);

    Edge AMA[MAX];  // Arborele minim de acoperire
    int ama_size = 0;
    int total_cost = 0;

    for (int i = 0; i < g.m; i++) {
        int u = g.edges[i].u;
        int v = g.edges[i].v;
        int cost = g.edges[i].cost;

        if (unionFind(&ds, u, v, 0)) {  // Dacă sunt în arbori diferiți
            unionFind(&ds, u, v, 1);  // Unim arborii
            AMA[ama_size++] = g.edges[i];
            total_cost += cost;
        }
    }

    printf("Arborele minim de acoperire:\n");
    for (int i = 0; i < ama_size; i++)
        printf("%d - %d : %d\n", AMA[i].u, AMA[i].v, AMA[i].cost);

    printf("Cost total al arborelui: %d\n", total_cost);
}

int main() {
    int n, x, y, c;
    scanf("%d", &n);
    Graf g = initGraph(n);

    while (scanf("%d%d%d", &x, &y, &c) == 3)
        g = insertEdge(g, x, y, c);

    kruskal(g);  // Aplicăm Kruskal

    return 0;
}
