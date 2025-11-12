#include <stdio.h>
#include <stdlib.h>

typedef struct graph {
    int n,m;
    int **a;
}graf;

graf initGraph(graf g, int n) {
    int i;
    g.n = n;
    g.m = 0;
    g.a = malloc( (n+1)*sizeof(int *));
    for(i=1; i<=n;i++)
        g.a[i] = calloc(n+1, sizeof(int));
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

graf removeEdge(graf g, int x, int y){
    g.a[x][y] = 0;
    g.m--;
    return g;
}

//eliminare varf
graf removeVertex(graf g, int x){
    int i;
    for(i = 1;i< g.n; i++){
        removeEdge(g,x,i);
        removeEdge(g,i,x);
    }
    return g;
}

int main(){
    int i,j,n,x,y;
    printf("Numarul de noduri din graf: ");
    scanf("%d",&n);
    graf g = initGraph(g,n);

    printf("Muchii din graf: ");
    while(scanf("%d%d",&x,&y)>0){
        g = insertEdge(g,x,y);
    }

    for(i=1;i<= g.n;i++)
       for(j=i+1; j <= g.n;j++)
            if(getEdge(g,i,j))
                printf("Exista muchia intre %d si %d\n", i, j);
    
     g = removeEdge(g, 1, 2);
      printf("Dupa eliminare, exista arcul (1,2)?\n%s\n", getEdge(g, 1, 2) ? "Da" : "Nu");

    printf("Matricea de adiacență:\n");
    for (i = 1; i <= g.n; i++) {
        for (j = 1; j <= g.n; j++) {
            printf("%d ", g.a[i][j]);
        }
        printf("\n");
    }

     // Eliberare memorie
    for (i = 1; i <= g.n; i++)
        free(g.a[i]);
    free(g.a);
    return 0;

}