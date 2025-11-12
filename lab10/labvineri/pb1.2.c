#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 100
#define INF 999999

typedef struct nod {
    int val;            // vârful adiacent
    int cost;           // costul muchiei către acest vârf
    struct nod *next;   // pointer la următorul nod în listă
} nod;

typedef struct graf {
    int n;              // numărul de noduri
    nod *a[MAX_NODES];  // liste de adiacență pentru fiecare nod
} graf;

// Inițializează un graf cu n noduri.
graf init_graf(int n) {
    graf g;
    g.n = n;
    for (int i = 1; i <= n; i++) {
        g.a[i] = NULL;
    }
    return g;
}

// Adaugă o muchie de la nodul x către nodul y cu costul specificat.
graf insert_edge(graf g, int x, int y, int cost) {
    nod *new_nod = (nod *)malloc(sizeof(nod));
    new_nod->val = y;
    new_nod->cost = cost;
    new_nod->next = g.a[x];
    g.a[x] = new_nod;
    return g;
}

// Caută în lista de adiacență a nodului x o muchie către nodul y și returnează costul acesteia;
// dacă muchia nu există, returnează INF.
int get_edge(graf g, int x, int y) {
    for (nod *p = g.a[x]; p != NULL; p = p->next) {
        if (p->val == y)
            return p->cost;
    }
    return INF;
}

// Algoritmul Dijkstra: calculează drumurile minime de la nodul 'source' către toate celelalte noduri.
// Rezultatul se stochează în vectorul d (de lungime n + 1).
void dijkstra(graf *g, int source, int d[], int n) {
    int visited[MAX_NODES] = {0};
    for (int i = 1; i <= n; i++) {
        d[i] = INF;
        visited[i] = 0;
    }
    d[source] = 0;
    
    for (int i = 1; i <= n; i++) {
        int min_node = -1;
        for (int j = 1; j <= n; j++) {
            if (!visited[j] && (min_node == -1 || d[j] < d[min_node]))
                min_node = j;
        }
        if (min_node == -1)
            break;
        visited[min_node] = 1;
        
        for (nod *p = g->a[min_node]; p != NULL; p = p->next) {
            int v = p->val;
            if (!visited[v] && d[min_node] + p->cost < d[v]) {
                d[v] = d[min_node] + p->cost;
            }
        }
    }
}

// Calculează pentru fiecare nod sursă drumurile minime și completează matricea costurilor minime.
void compute_all_distances(graf *g, int dist_matrix[][MAX_NODES]) {
    int d[MAX_NODES];
    int n = g->n;
    for (int i = 1; i <= n; i++) {
        dijkstra(g, i, d, n);
        for (int j = 1; j <= n; j++) {
            dist_matrix[i][j] = d[j];
        }
    }
}

// Găsește și afișează perechea de noduri cu distanța maximă (dar finită)
// pe baza matricei de costuri minime.
void find_max_distance(graf *g, int dist_matrix[][MAX_NODES]) {
    int max_distance = -1, u = -1, v = -1;
    int n = g->n;
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (dist_matrix[i][j] < INF && dist_matrix[i][j] > max_distance) {
                max_distance = dist_matrix[i][j];
                u = i;
                v = j;
            }
        }
    }
    printf("distanta maxima este %d intre varfurile %d si %d.\n", max_distance, u, v);
}

// Afișează matricea costurilor minime.
void print_matrix(int n, int dist_matrix[][MAX_NODES]) {
    printf("matricea costurilor minime:\n");
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            if (dist_matrix[i][j] == INF)
                printf("INF ");
            else
                printf("%d ", dist_matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int n, x, y, cost;
    scanf("%d", &n);
    graf g = init_graf(n);
    
    // Citim muchiile: fiecare linie conține x, y și cost.
    while (scanf("%d %d %d", &x, &y, &cost) == 3)
        g = insert_edge(g, x, y, cost);
    
    int dist_matrix[MAX_NODES][MAX_NODES];
    compute_all_distances(&g, dist_matrix);
    find_max_distance(&g, dist_matrix);
    print_matrix(g.n, dist_matrix);
    
    // Eliberare memorie: parcurgem fiecare listă de adiacență folosind for.
    for (int i = 1; i <= g.n; i++) {
        for (nod *p = g.a[i]; p != NULL; ) {
            nod *next = p->next;
            free(p);
            p = next;
        }
    }
    return 0;
}
