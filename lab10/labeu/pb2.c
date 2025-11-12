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

//-----------------------------------------------------------------------------
typedef struct QueueNode {
    int data;
    struct QueueNode *next;
} QueueNode, *Queue;

Queue initQueue() {
    return NULL;
}

int isEmptyQueue(Queue q) {
    return q == NULL;
}

Queue enqueue(Queue q, int el) {
    QueueNode *newNode = (QueueNode *)malloc(sizeof(QueueNode));
    if (!newNode) {
        printf("Memorie insuficientă\n");
        return q;
    }
    newNode->data = el;
    newNode->next = NULL;
    
    if (q == NULL) {
        return newNode;
    } else {
        QueueNode *temp = q;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    return q;
}

int dequeue(Queue *q) {
    if (isEmptyQueue(*q)) {
        printf("Coada este goală\n");
        return -1;  // sau altă valoare de eroare
    }
    int el = (*q)->data;
    QueueNode *temp = *q;
    *q = (*q)->next;
    free(temp);
    return el;
}

int bfs(graf g, int v, int culori[]) {
    int x, y;
    Queue q;  
    q = initQueue();
    culori[v] = 1;
    q = enqueue(q, v); 
    while (!isEmptyQueue(q)) {
        x = dequeue(&q);
        for (y = 1; y <= g.n; y++)
            if (getEdge(g, x, y)) {
               if( culori[y] == -1){
                culori[y] = 1 - culori[x];
                q = enqueue(q, y);
               }
               else if(culori[y] == culori[x])
                return 0;
            }
    }
    return 1;
}

int bipartit(graf g){
    int culori[MAX], i;
    for( i = 1; i <= g.n ; i++)
        culori[i] = -1;

    for ( i = 1; i <= g.n ; i++)
        if(culori[i] == -1) 
            if( !bfs(g,i,culori))
                return 0;
        
    return 1;
}
int main(){
    int n, i, j, x,y;
    scanf("%d", &n);
    graf g = initGraf(g,n);
    while(scanf("%d%d",&x,&y)==2)
        g = insertEdge(g,x,y);
    if(bipartit(g))
        printf("E biparit\n");
    else printf("Nu e biparit\n");
    return 0;
}

