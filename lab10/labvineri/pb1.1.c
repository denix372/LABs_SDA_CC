#include <stdio.h>
#include <stdlib.h>
#define INF 99999

typedef struct graf {
    int n, m;
    int **cost;  // cost[i][j] reprezintă costul drumului de la i la j
} graf;

// Inițializare graf cu n vârfuri: pentru i==j cost 0, iar pentru i ≠ j cost = INF.
graf init_graph(graf g, int n) {
    g.n = n;
    g.m = 0;
    g.cost = malloc((n + 1) * sizeof(int *));
    int i, j;
    for(i = 0; i <= n; i++){
        g.cost[i] = malloc((n + 1) * sizeof(int));
        for(j = 0; j <= n; j++){
            if(i == j)
                g.cost[i][j] = 0;
            else
                g.cost[i][j] = INF;
        }
    }
    return g;
}

// Inserare arc de la x la y cu costul c
graf insert_edge(graf g, int x, int y, int c) {
    g.cost[x][y] = c;
    return g;
}

// Algoritmul Floyd-Warshall pentru calcularea drumurilor minime
void floyd_warshall(graf g) {
    int i, j, k;
    for (k = 1; k <= g.n; k++) {
        for (i = 1; i <= g.n; i++) {
            for (j = 1; j <= g.n; j++) {
                if(g.cost[i][k] < INF && g.cost[k][j] < INF &&
                   g.cost[i][j] > g.cost[i][k] + g.cost[k][j])
                {
                    g.cost[i][j] = g.cost[i][k] + g.cost[k][j];
                }
            }
        }
    }
}

// Afișează matricea costurilor
void print_cost_matrix(graf g) {
    int i, j;
    printf("Matricea costurilor minime:\n");
    for (i = 1; i <= g.n; i++) {
        for (j = 1; j <= g.n; j++) {
            if(g.cost[i][j] == INF)
                printf("INF ");
            else
                printf("%d ", g.cost[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int n, x, y, c;
    scanf("%d", &n);
    graf g = init_graph(g, n);
    
    // Citim arcele. Fiecare linie conține: x y cost.
    while(scanf("%d%d%d", &x, &y, &c) == 3)
        g = insert_edge(g, x, y, c);
    
    // Calculăm drumurile minime între toate perechile.
    floyd_warshall(g);
    
    // Afișăm matricea de costuri minime (opțional, pentru verificare).
    print_cost_matrix(g);
    
    // Găsim perechea (i, j) pentru care cost[i][j] este maxim (între cele ce există).
    int max_cost = -1, u = -1, v = -1;
    int i, j;
    for(i = 1; i <= g.n; i++){
        for(j = 1; j <= g.n; j++){
            if(i != j && g.cost[i][j] < INF && g.cost[i][j] > max_cost){
                max_cost = g.cost[i][j];
                u = i;
                v = j;
            }
        }
    }
    
    if(max_cost == -1)
        printf("Nu există drumuri între vârfuri distincte.\n");
    else
        printf("Distanța maximă este %d, între vârfurile %d și %d.\n", max_cost, u, v);
    
    return 0;
}
