#include <stdio.h>
#include <stdlib.h>

typedef struct graf{
    int n,m;
    int **a;
}graf;

graf initGraf(graf g , int n){
    g.n = n;
    g.m = 0;
    g.a = malloc((n+1)*sizeof(int *));
    int i,j;
    for(i=0; i<= g.n;i++)
        g.a[i] = calloc(n+1, sizeof(int));
    return g;
}

graf insertGraf(graf g, int x, int y){
    g.a[x][y] = 1;
    g.a[y][x] = 1;
    g.m++;
    return g;
}

int getEdge(graf g, int x, int y){
    return g.a[x][y];
}

graf removeEdge(graf g, int x, int y){
    g.a[x][y] = 0;
    g.a[y][x] = 0;
    g.m--;
    return g;
}

graf removeVertex(graf g, int x){
    int i;
    for(i=1; i<= g.n ; i++){
        removeEdge(g,x,i);
        removeEdge(g,i,x);
    }
    return g;
}

//------------------------- 1. Verificare graf conex --------------------------
void DFS(graf g, int start, int *visited){
    visited[start] = 1;
    int i;
    for(i = 1; i <= g.n ; i++)
        if(g.a[start][i] && !visited[i])
            DFS(g,i,visited);
}

int Conex(graf g){
    int *visited = calloc(g.n + 1, sizeof(int));
    DFS(g,1,visited);

    for(int i=1;i<=g.n;i++)
        if(!visited[i])
            return 0;

    free(visited);
    return 1;
}

//----------------------- 2. Verificare graf eulerian -------------------------

int eulerian(graf g){
    if(!Conex(g))
        return 0;

    int i,j;
    for(i= 1; i <= g.n; i++){
        int grad = 0;
        for(j = 1; j<= g.n ; j++)
            if(getEdge(g,i,j)) 
                grad++;
        if(grad %2 != 0)
            return 0;
    }

    return 1;
}


//-------------------- 3. Verificare graf hamiltonian ------------------------
int isValid(int v, int path[], int pos, graf g){
    if(!getEdge(g, path [ pos - 1 ],v))
        return 0;
    for(int i=0;i<pos; i++)
        if(path[i]==v) return 0;
    return 1;
}

int hamiltonianCycle(graf g, int path[], int pos){
    if(pos == g.n)
        return getEdge(g, path[pos-1], path[0]);

    for(int v = 1; v <= g.n; v++){
        if(isValid(v,path,pos,g)){
            path[pos] = v;
            if(hamiltonianCycle(g,path, pos + 1))
                return 1;
            path[pos ] = -1;
        }
    }
    return 0;
}

int hamiltonian(graf g) {
    int path[g.n];
    for(int i=0;i< g.n; i++)
        path[i] = -1;
    path[0] = 1;
    return hamiltonianCycle(g,path,1);
}

int main(){
    int i,j,n,x,y;
    printf("Numarul de noduri (N) este: ");
    scanf("%d", &n);

    graf g = initGraf(g,n);

    printf("Scrie lista de muchii:\n");
    while(scanf("%d%d",&x,&y)>0)
        g = insertGraf(g,x,y);

    printf("Graful este conex?\n%s\n", Conex(g) ? "Da" : "Nu");
    printf("Graful este eulerian?\n%s\n", eulerian(g) ? "Da" : "Nu");
    printf("Graful este hamiltonian?\n%s\n", hamiltonian(g) ? "Da" : "Nu");
   
    for(i=1; i<=g.n;i++)
        free(g.a[i]);
    free(g.a);
    return 0;
}