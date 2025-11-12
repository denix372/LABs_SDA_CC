/*Drumul de lungime minima intre nodurile a si b (-1 daca nu exista).*/
#include <stdio.h>
#include <stdlib.h>
#define M 100

typedef struct {
    int n,m;
    int **a;
}graf;

typedef struct QueueNode {
    int data;
    struct QueueNode *next;
} QueueNode, *Queue;

graf initgraf(graf g, int n){
    int i;
    g.n = n;
    g.m = 0;
    g.a = malloc( (n+1)*sizeof(int *));
    for(i=1;i<=n;i++)
        g.a[i] = calloc((n + 1), sizeof(int));;
    return g;
}

graf insertEdge(graf g, int x, int y) {
    g.a[x][y] = 1;
    g.m++;
    return g;
}

int getEdge(graf g, int x, int y) { 
    return g.a[x][y]; 
}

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

void dist_min(graf g , int v, int vazut[], int d[], int p[]){
    int x, y;
    Queue q = initQueue();
    q = enqueue(q,v);

    vazut[v] = 1;
    d[v] = p[v] = 0;

    while(!isEmptyQueue(q)){
        x = dequeue(&q);

        for(y = 1; y <= g.n ; y++)
            if(getEdge(g,x,y) && vazut[y]==0){
                q = enqueue(q,y);
                vazut[y]= 1;
                d[y] = d[x] + 1;
                p[y] = x;
            }
    }
    
}

int main() {
    int n, x, y;
    printf("Numar noduri: ");
    scanf("%d", &n);

    graf g = initgraf(g, n);

    printf("Introdu muchiile (x y), EOF pentru oprire:\n");
    while (scanf("%d %d", &x, &y) == 2)
        g = insertEdge(g, x, y);

    for (int i = 1; i <= g.n; i++) {
        int vazut[M] = {0};  // Vector de vizitare
        int d[M];  // Vector de distanțe
        int p[M];  // Vector de predecesori
        
        for (int j = 1; j <= g.n; j++) {
            d[j] = M;  
            p[j] = -1;
        }

        dist_min(g, i, vazut, d, p);

        printf("\nDistanțe minime de la %d:\n", i);
        for (int j = 1; j <= g.n; j++) {
            if (j != i)
                printf("Nodul %d: dist = %d, pred = %d\n", j, (d[j] == M ? -1 : d[j]), p[j]);
        }
    }

    for (int i = 1; i <= g.n; i++)
        free(g.a[i]);
    free(g.a);

    return 0;
}
