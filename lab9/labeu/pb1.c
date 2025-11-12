#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int n,m;
    int **a;
}graf;

graf initGraph(graf g, int n){
    int i;
    g.n = n;
    g.m = 0;
    g.a = malloc( (n+1)*sizeof(int *));
    for( i = 1; i <= n; i++)
        g.a[i] = calloc(n+1, sizeof(int *));
    return g;
}

graf insertEdge(graf g, int x, int y){
    g.a[x][y] = g.a[y][x] = 1;
    g.m++;
    return g;
}

int getEdge(graf g, int x, int y){
    return g.a[x][y];
}

void dfs(graf g, int v, int *vazut){
    vazut[v] = 1;
    for(int w = 1; w<=g.n; w++)
        if(getEdge(g,v,w) && !vazut[w])
            dfs(g,w,vazut);
}

int nrConex(graf g){
    int *vazut = calloc(g.n + 1, sizeof(int));
    int nr = 0;

    for(int v= 1; v<=g.n; v++){
        if(!vazut[v]){
            nr++;
            dfs(g,v,vazut);
        }
    }
    free(vazut);
    return nr;
}

int main(){
    int n,i,j,x,y;
    scanf("%d",&n);
    graf g = initGraph(g,n);

    while(scanf("%d%d",&x,&y)==2)
        g = insertEdge(g,x,y);

    
    printf("Numar componente conexe: %d\n", nrConex(g));

    for (int i = 1; i <= g.n; i++)
        free(g.a[i]);
    free(g.a);

    return 0;
}