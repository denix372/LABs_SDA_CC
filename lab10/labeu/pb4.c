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

void dfs(graf g, int v, int vizitat[]) {
    vizitat[v] = 1;
    for (int i = 1; i <= g.n; i++) {
        if (g.a[v][i] && !vizitat[i]) { 
            dfs(g, i, vizitat);
        }
    }
}

int nr_comp_conex(graf g){
    int nr = 0, i, vizitat[MAX] = {0};
    for( i = 1; i <= g.n ; i++){
        if(!vizitat[i]){
            dfs(g,i,vizitat);
            nr++;
        }
    }
    return nr;
}

int main(){
    int n, x, y;
    scanf("%d", &n);
    graf g = initGraf(g, n);

    while(scanf("%d%d", &x, &y) == 2)
        g = insertEdge(g, x, y);

   printf("%d\n", nr_comp_conex(g));

    return 0;
}
