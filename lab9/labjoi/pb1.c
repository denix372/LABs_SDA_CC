#include <stdio.h>
#include <stdlib.h>

typedef struct nod{
    int val;
    struct nod *next;
}nod;

typedef struct graf{
    int n;
    nod *a[100];
}graf;

graf initGraph(graf g, int n){
    int i;
    g.n = n;
    for(i=0;i<=g.n;i++)
        g.a[i] = NULL;
    return g;
}

graf insertEdge(graf g, int x, int y){
    nod *nou = malloc(sizeof(nod));
    nou->val = y;
    nou->next = g.a[x];
    g.a[x] = nou;
    return g;
}

int getEdge(graf g, int x, int y){
    nod *p;
    for(p = g.a[x]; p!=NULL ; p = p->next)
        if(y == p->val)
            return 1;
    return 0;
}

void printGraph(graf g){
    int i;
    for(i=1;i<=g.n;i++){
        printf("%d -> ", i);
        nod *p;
        for(p = g.a[i]; p!=NULL; p= p->next)
            printf("%d, ", p->val);
        printf("\n");
    }
}

int main(){
    int i,j,n,x,y;
    printf("Numarul de noduri din graf:");
    scanf("%d",&n);
    graf g = initGraph(g,n);

    while(scanf("%d%d",&x,&y)>0){
        g = insertEdge(g, x, y);
    }

    printGraph(g);
    return 0;

}