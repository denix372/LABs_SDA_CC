#include <stdio.h>
#include <stdlib.h>
#define INF 99999

typedef struct graf {
    int n, m;
    int **cost;
} graf;

graf init_graf(graf g, int n) {
    int i, j;
    g.n = n;
    g.m = 0;
    g.cost = malloc(sizeof(int *) * (n + 1));
    for(i = 0; i <= n; i++){
        g.cost[i] = calloc(n+1, sizeof(int));
        for(j = 0; j <= n; j++){
            if(i == j)
                g.cost[i][j] = 0;
            else
                g.cost[i][j] = INF;
        }
    }
    return g;
}

graf insert_edge(graf g, int x, int y, int cost) {
    // Deoarece graful este neorientat, se setează costul pe ambele direcții.
    g.cost[x][y] = cost;
    g.cost[y][x] = cost;
    return g;
}

int get_edge(graf g, int x, int y) {
    return g.cost[x][y];
}

// Implementarea algoritmului lui Prim folosind matricea de adiacență
void prim(graf g) {
    int n = g.n;
    int key[n+1], parent[n+1], visited[n+1], i, j;
    
    // Inițializare: toate cheile sunt INF, nicio nod nu este selectat
    for(i = 1; i <= n; i++){
        key[i] = INF;
        visited[i] = 0;
    }
    key[1] = 0;   // Alegem nodul 1 ca punct de pornire
    parent[1] = -1;
    
    // Pentru fiecare dintre cele n noduri, selectăm nodul cu cheia minimă care nu a fost inclus în MST
    for(i = 1; i <= n; i++){
        int u = -1;
        for(j = 1; j <= n; j++)
            if(!visited[j] && (u == -1 || key[j] < key[u]))
                u = j;
        
        visited[u] = 1;
        
        // Actualizează cheile tuturor vecinilor nodului u
        for(j = 1; j <= n; j++)
            if(get_edge(g, u, j) < INF && !visited[j] && get_edge(g, u, j) < key[j]){
                key[j] = get_edge(g, u, j);
                parent[j] = u;
            }
    }
    
    // Afișează arborele de cost minim și calculează costul total
    int totalCost = 0;
    printf("Arborele partial de cost minim:\n");
    for(i = 2; i <= n; i++){
        if(parent[i] != -1){
            printf("%d - %d  (cost: %d)\n", parent[i], i, get_edge(g, parent[i], i));
            totalCost += get_edge(g, parent[i], i);
        }
    }
    printf("Cost total: %d\n", totalCost);
}

void print_matrix(graf g) {
    int i, j;
    printf("Matricea de adiacență:\n");
    for(i = 1; i <= g.n; i++){
        for(j = 1; j <= g.n; j++){
            if(g.cost[i][j] == INF)
                printf("INF ");
            else
                printf("%d ", g.cost[i][j]);
        }
        printf("\n");
    }
}

int main(){
    int n, x, y, cost;
    scanf("%d", &n);
    graf g = init_graf(g, n);
    
    while(scanf("%d%d%d", &x, &y, &cost) == 3)
        g = insert_edge(g, x, y, cost);
    
    print_matrix(g);
    prim(g);
    
    // Eliberare memorie: folosim for pentru fiecare listă de noduri
    int i;
    for(i = 0; i <= g.n; i++){
        free(g.cost[i]);
    }
    free(g.cost);
    
    return 0;
}
