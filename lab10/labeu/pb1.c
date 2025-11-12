#include <stdio.h>
#include <stdlib.h>
#define MAX 100

typedef struct graf{
    int n,m;
    int **a;
}graf;

graf initGraf(graf g, int n){
    g.n = n;
    g.m = 0;
    g.a = malloc(sizeof(int *) * (n+ 1));
    int i;
    for(i = 0; i <= n; i++)
        g.a[i] = calloc(n+ 1, sizeof(int));
    return g;
}

graf insertEdge(graf g, int x, int y){
    g.a[x][y] = 1;
    g.m++;
    return g;
}

int getEdge(graf g, int x, int y){
    return g.a[x][y];
}

int dfs(graf g, int v, int vazut[], int parent, int *ok){
    vazut[v] = 1;
    int i;
    for(i = 1 ; i <= g.n ; i++) {
        if( g.a[v][i]) {
            if( !vazut[i]) {
                dfs(g, i, vazut, v, ok);
            } else if (i != parent){
                *ok = 1;
            }
        }
    }
}

int arbore(graf g){
    int visited[MAX] = {0};
    int i, ok = 0;
    dfs(g,1, visited, -1, &ok);
    for(i=1 ; i <= g.n ; i++)
        if(!visited[i])
            return 0;
    if(ok || g.m != g.n - 1)
        return 0;
    return 1;
}

int main(){
    int n, i, j, x,y;
    scanf("%d", &n);
    graf g = initGraf(g,n);
    while(scanf("%d%d",&x,&y)==2)
        g = insertEdge(g,x,y);
    if(arbore(g))
        printf("E arbore\n");
    else printf("Nu e arbore\n");
    return 0;
}

