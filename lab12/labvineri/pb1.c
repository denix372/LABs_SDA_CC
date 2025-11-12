#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define INF INT_MAX
typedef struct {
    int n, m;
    int **a;  // adresa matrice de adiacență ponderată
} Graf;

// Funcție de inițializare a grafului
Graf initGraph(Graf g, int n) {
    g.n = n;
    g.m = 0;
    g.a = (int **)malloc((n + 1) * sizeof(int *));
    
    for (int i = 1; i <= n; i++) {
        g.a[i] = (int *)malloc((n + 1) * sizeof(int));
        for (int j = 1; j <= n; j++) {
            g.a[i][j] = (i == j) ? 0 : INF;
        }
    }
    return g;
}

// Funcție de adăugare a muchiei (x,y) cu cost w
Graf insertEdge(Graf g, int x, int y, int w) {
    g.a[x][y] = w;
    g.a[y][x] = w;  // Graf neorientat
    g.m++;
    return g;
}

// Algoritmul Floyd-Warshall pentru drumuri minime
void floydWarshall(Graf g) {
    for (int k = 1; k <= g.n; k++) {
        for (int i = 1; i <= g.n; i++) {
            for (int j = 1; j <= g.n; j++) {
                if (g.a[i][k] != INF && g.a[k][j] != INF && g.a[i][j] > g.a[i][k] + g.a[k][j]) {
                    g.a[i][j] = g.a[i][k] + g.a[k][j];
                }
            }
        }
    }
}

int main() {
    int N, M, x, y, w;
    Graf g;
    
    printf("Introduceți numărul de noduri și muchii: ");
    scanf("%d%d", &N, &M);
    
    g = initGraph(g, N);

    printf("Introduceți muchiile și costurile lor:\n");
    for (int i = 0; i < M; i++) {
        scanf("%d%d%d", &x, &y, &w);
        g = insertEdge(g, x, y, w);
    }

    // Aplicăm algoritmul
    floydWarshall(g);

    // Citim nodurile pentru drum minim
    printf("Introduceți nodurile x și y pentru drum minim: ");
    scanf("%d %d", &x, &y);

    if (g.a[x][y] == INF)
        printf("Nu există drum între %d și %d.\n", x, y);
    else
        printf("Drumul minim între %d și %d este %d.\n", x, y, g.a[x][y]);

    // Eliberare memorie
    for (int i = 1; i <= g.n; i++)
        free(g.a[i]);
    free(g.a);

    return 0;
}
