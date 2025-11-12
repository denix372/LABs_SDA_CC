#include <stdio.h>
#include <stdlib.h>

#define M 100  // Dimensiunea maximă a grafului

typedef struct nod {
    int val;
    struct nod *next;
} Nod, *PNod;

typedef struct graf {
    int n;
    PNod a[M];  // Liste de adiacență
} graf;

// Inițializare graf
graf initGraf(graf g, int n) {
    int i;
    g.n = n;
    for (i = 1; i <= n; i++)
        g.a[i] = NULL;
    return g;
}

// Adăugare muchie (pentru graf neorientat)
graf insertGraf(graf g, int x, int y) {
    PNod nou1 = (PNod)malloc(sizeof(Nod));
    nou1->val = y;
    nou1->next = g.a[x];
    g.a[x] = nou1;

    PNod nou2 = (PNod)malloc(sizeof(Nod));
    nou2->val = x;
    nou2->next = g.a[y];
    g.a[y] = nou2;

    return g;
}

// Verificare existență muchie
int getEdge(graf g, int x, int y) {
    PNod p;
    for (p = g.a[x]; p != NULL; p = p->next)
        if (y == p->val)
            return 1;
    return 0;
}


//------------------------- 1. Verificare graf conex --------------------------
void DFS(graf g, int start, int *visited){
    visited[start] = 1;
    PNod p;
    for (p = g.a[start]; p != NULL; p = p->next) {
        if (!visited[p->val])
            DFS(g, p->val, visited);
    }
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

   for (int i = 1; i <= g.n; i++) {
        int grad = 0;
        PNod p;
        for (p = g.a[i]; p != NULL; p = p->next)
            grad++;

        if (grad % 2 != 0)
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
   
    return 0;
}