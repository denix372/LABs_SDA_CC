#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define INF INT_MAX

typedef struct {
    int n, m;
    int **a;
} Graf;

Graf initGraph(Graf g, int n) {
    int i;
    g.n = n;
    g.m = 0;
    g.a = (int**) malloc((n + 1) * sizeof(int*));
    for (i = 1; i <= n; i++) {
        g.a[i] = (int*) calloc((n + 1), sizeof(int));
    }
    return g;
}

//algoritmul lui prim pentru arborele de acoperire
void prim(Graf g) {
    int *visited = (int*) calloc(g.n + 1, sizeof(int));
    int *key = (int*) malloc((g.n + 1) * sizeof(int));
    int *parent = (int*) malloc((g.n + 1) * sizeof(int));
    int i, j, u, minKey;

    for (i = 1; i <= g.n; i++) {
        key[i] = INF;
        visited[i] = 0;
        parent[i] = -1;
    }

    key[1] = 0; //pornim de la primul nod

    for (i = 1; i <= g.n; i++) {
        minKey = INF;
        for (j = 1; j <= g.n; j++) {
            if (!visited[j] && key[j] < minKey) {
                minKey = key[j];
                u = j;
            }
        }

        visited[u] = 1;

        for (j = 1; j <= g.n; j++) {
            if (g.a[u][j] && !visited[j] && g.a[u][j] < key[j]) {
                key[j] = g.a[u][j];
                parent[j] = u;
            }
        }
    }

    printf("Arborele de acoperire:\n");
    for (i = 2; i <= g.n; i++) {
        if (parent[i] != -1) {
            printf("%d - %d\n", parent[i], i);
        }
    }

    free(visited);
    free(key);
    free(parent);
}

int main() {
    Graf g;
    int n = 5;
    g = initGraph(g, n);

    //adaugam muchii cu cost uri
    g.a[1][2] = 2; g.a[2][1] = 2;
    g.a[1][3] = 3; g.a[3][1] = 3;
    g.a[2][3] = 1; g.a[3][2] = 1;
    g.a[2][4] = 5; g.a[4][2] = 5;
    g.a[3][4] = 4; g.a[4][3] = 4;
    g.a[3][5] = 6; g.a[5][3] = 6;
    g.a[4][5] = 7; g.a[5][4] = 7;

    prim(g);

    for (int i = 1; i <= n; i++) {
        free(g.a[i]);
    }
    free(g.a);

    return 0;
}
