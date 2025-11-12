#include <stdio.h>
#include <stdlib.h>
#define INF 99999
#define MAX 100

typedef struct {
    int n, m;
    int **cost;  // cost[i][j] reprezintă costul drumului de la i la j
} Graf;

// Inițializare graf
Graf initGraph(int n) {
    Graf g;
    g.n = n;
    g.m = 0;
    g.cost = (int **)malloc((n + 1) * sizeof(int *));
    for (int i = 1; i <= n; i++) {
        g.cost[i] = (int *)malloc((n + 1) * sizeof(int));
        for (int j = 1; j <= n; j++)
            g.cost[i][j] = (i == j) ? 0 : INF;  // Inițializare INF pentru drumuri inexistente
    }
    return g;
}

// Inserare arc x->y cu cost
Graf insertEdge(Graf g, int x, int y, int c) {
    g.cost[x][y] = c;
    return g;
}

// Algoritmul Floyd–Warshall
void floydWarshall(Graf g) {
    int i, j, k;
    for (k = 1; k <= g.n; k++)
        for (i = 1; i <= g.n; i++) 
            for (j = 1; j <= g.n; j++) 
                if (g.cost[i][k] < INF && g.cost[k][j] < INF) 
                    if (g.cost[i][j] > g.cost[i][k] + g.cost[k][j])
                        g.cost[i][j] = g.cost[i][k] + g.cost[k][j];
}

// Afișează matricea costurilor minime
void printCostMatrix(Graf g) {
    int i, j;
    printf("Matricea costurilor minime:\n");
    for (i = 1; i <= g.n; i++) {
        for (j = 1; j <= g.n; j++) {
            if (g.cost[i][j] == INF)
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
    Graf g = initGraph(n);

    while (scanf("%d%d%d", &x, &y, &c) == 3)
        g = insertEdge(g, x, y, c);

    floydWarshall(g);
    printCostMatrix(g);

    return 0;
}
