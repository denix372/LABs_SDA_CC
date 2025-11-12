#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct graf{
    int n, m;
    int **a;
} graf;

graf initGraf(graf g, int n){
    g.n = n;
    g.m = 0;
    g.a = malloc(sizeof(int *) * (n+1));

    for (int i = 0; i <= n; i++)
        g.a[i] = calloc(n + 1, sizeof(int));

    return g;
}

graf insertEdge(graf g, int x, int y){
    g.a[x][y] = 1;  // Muchie orientată
    g.m++;
    return g;
}

void dfsArbore(graf g, int v, int vizitat[], graf *arbore) {
    vizitat[v] = 1;

    for (int i = 1; i <= g.n; i++) {
        if (g.a[v][i] && !vizitat[i]) { 
            *arbore = insertEdge(*arbore, v, i); 
            dfsArbore(g, i, vizitat, arbore);
        }
    }
}

graf arboreAcoperire(graf g, int start) {
    graf arbore = initGraf(arbore, g.n);
    int vizitat[MAX] = {0};
    dfsArbore(g, start, vizitat, &arbore);
    return arbore;
}

void afisareGraf(graf g) {
    printf("Muchii ale arborelui de acoperire:\n");
    for (int i = 1; i <= g.n; i++) {
        for (int j = 1; j <= g.n; j++) {
            if (g.a[i][j])
                printf("%d -> %d\n", i, j);
        }
    }
}

int main(){
    int n, x, y;
    scanf("%d", &n);
    graf g = initGraf(g, n);

    while(scanf("%d%d", &x, &y) == 2)
        g = insertEdge(g, x, y);

    int start = 1; 
    graf arbore = arboreAcoperire(g, start);

    afisareGraf(arbore);

    return 0;
}
