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

int dfsCicle(graf g, int v, int parinte, int *vazut) {
    vazut[v] = 1;
    for (int w = 1; w <= g.n; w++) {
        if (getEdge(g, v, w)) { 
            if (!vazut[w]) {  
                if (dfsCicle(g, w, v, vazut))
                    return 1;
            } else if (w != parinte) { 
                return 1; 
            }
        }
    }
    return 0;  
}


int arbore(graf g){
    if(g.m != g.n - 1)
        return 0;

    int *vazut = calloc(g.n + 1, sizeof(int));
    dfs(g,1,vazut);

    int i;
    for(i = 1; i <= g.n; i++)
        if(!vazut[i])
            return 0;

    for(i = 1; i<= g.n; i++)
            vazut[i] = 0;
    if(dfsCicle(g,1,-1,vazut))
        return 0;

    free(vazut);
    return 1;
}

int main(){
    int n,i,j,x,y;
    scanf("%d",&n);
    graf g = initGraph(g,n);

    while(scanf("%d%d",&x,&y)==2)
        g = insertEdge(g,x,y);

    
    if(arbore(g))
        printf("E arbore\n");
    else printf("Nu e arbore\n");

    for (int i = 1; i <= g.n; i++)
        free(g.a[i]);
    free(g.a);

    return 0;
}