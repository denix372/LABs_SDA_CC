#include <stdio.h>
#include <stdlib.h>
#define INF 99999
#define MAX 100

typedef struct {
    int n, m;
    int **cost;  // cost[i][j] reprezintă costul muchiei de la i la j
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

int getEdge(Graf g, int x, int y){
    return g.cost[x][y];
}

//-----------------------------------------------------------------------------
void dijkstra(Graf g, int start) {
    int d[MAX], s[MAX] = {0};  // Vector de distanțe și vector de vizitat
    int dmin, jmin, i, j, k;

    // Inițializare distanțe
    for (i = 1; i <= g.n; i++)
        d[i] = getEdge(g, start, i);
    d[start] = 0;
    s[start] = 1;  // Marcăm nodul de start ca vizitat
    
    for (i = 1; i < g.n; i++) {  // Procesăm n-1 noduri
        dmin = INF;  // Căutăm nodul cu distanța minimă
        for (j = 1; j <= g.n; j++)
            if (!s[j] && d[j] < dmin) {
                dmin = d[j];
                jmin = j;
            }
        
        s[jmin] = 1;  // Marcăm nodul selectat ca vizitat
        
        // Actualizăm distanțele către vecinii săi
        for (k = 1; k <= g.n; k++)
            if (d[k] > d[jmin] + getEdge(g, jmin, k)) 
                d[k] = d[jmin] + getEdge(g, jmin, k);
            
    }
    
    // Afișăm rezultatul
    printf("Distanțe minime de la nodul %d:\n", start);
    for (i = 1; i <= g.n; i++) {
        if (d[i] == INF)
            printf("Nodul %d nu este accesibil\n", i);
        else
            printf("Nodul %d -> Distanța minimă: %d\n", i, d[i]);
    }
}

//-----------------------------------------------------------------------------


int main() {
    int n, x, y, c, start;
    scanf("%d%d", &n, &start);
    Graf g = initGraph(n);

    // Citim arcele și costurile lor
    while (scanf("%d%d%d", &x, &y, &c) == 3)
        g = insertEdge(g, x, y, c);

    
    dijkstra(g, start);  // Aplicăm Dijkstra de la nodul start

    return 0;
}
