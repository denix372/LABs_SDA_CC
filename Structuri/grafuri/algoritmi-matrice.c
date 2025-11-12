#include <stdio.h>
#include <stdlib.h>
#define M 100
#define INF 99999

typedef struct {
    int n,m;
    int **a;
}Graf;

typedef struct QueueNode {
    int data;
    struct QueueNode *next;
} QueueNode, *Queue;

Graf initGraph(Graf g, int n) {
    int i, j;
    g.n = n;
    g.m = 0;
    g.a = malloc((n + 1) * sizeof(int *));
    for(i = 1; i <= n; i++) {
        g.a[i] = calloc(n + 1, sizeof(int ));
        for(j= 1; j <= n; j++)
            if(i!=j) g.a[i][j] = INF;
            else g.a[i][j] = 0;
    }
    return g;
}

Graf insertEdge(Graf g, int x, int y, int cost) {
    g.a[x][y] = cost;
    g.m++;
    return g;
}

int getEdge(Graf g, int x, int y) {
    return g.a[x][y];
}


void floydWarshall(Graf g) {
    int dist[M][M], i, j, k;

    for (i = 1; i <= g.n; i++)
        for (j = 1; j <= g.n; j++)
            dist[i][j] = g.a[i][j];

    for (k = 1; k <= g.n; k++) 
        for (i = 1; i <= g.n; i++) 
            for (j = 1; j <= g.n; j++) 
                if (dist[i][k] + dist[k][j] < dist[i][j])
                    dist[i][j] = dist[i][k] + dist[k][j];

    printf("Matricea distanțelor minime:\n");
    for (i = 1; i <= g.n; i++) {
        for (j = 1; j <= g.n; j++) {
            if (dist[i][j] == INF)
                printf("INF ");
            else
                printf("%d ", dist[i][j]);
        }
        printf("\n");
    }
}


void dijkstra(Graf g, int p[]) {
    // Aici recreăm logica lui dijkstra, adăugând inițializarea
    int d[M], s[M] ={0}, dmin, jmin, i, j;

    for (i = 2; i <= g.n; i++) {
        p[i] = 1;
        d[i] = getEdge(g, 1, i);
    }
    
    s[1] = 1;
    for (i = 2; i <= g.n; i++) {
        dmin = INF;
        for (j = 2; j <= g.n; j++)
            if (s[j] == 0 && dmin > d[j]) {
                dmin = d[j];
                jmin = j;
            }
        s[jmin] = 1;
        for (j = 2; j <= g.n; j++)
            if (d[j] > d[jmin] + getEdge(g, jmin, j)) {
                d[j] = d[jmin] + getEdge(g, jmin, j);
                p[j] = jmin;
            }
    }

    // Afișare rezultate Dijkstra
    printf("\nDijkstra: Drumuri minime de la nodul 1:\n");
    for (i = 2; i <= g.n; i++){
        if(d[i] == INF)
            printf("Nodul %d: INF, pred = %d\n", i, p[i]);
        else
            printf("Nodul %d: dist = %d, pred = %d\n", i, d[i], p[i]);
    }
}

int main() {
    int i, j;
    Graf g;
    
    // Inițializare graf cu 5 noduri
    g = initGraph(g, 5);

    // Adăugare arce
    g = insertEdge(g, 1, 2, 3);
    g = insertEdge(g, 1, 3, 4);
    g = insertEdge(g, 2, 4, 5);
    g = insertEdge(g, 3, 5, 6);
    g = insertEdge(g, 5, 2, 6);
    g = insertEdge(g, 4, 1, 2);

    floydWarshall(g);

    int p[M] = {0};
    dijkstra(g, p);

    // Eliberare memorie
    for (i = 1; i <= g.n; i++)
        free(g.a[i]);
    free(g.a);
    return 0;
}
