#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct graf{
    int n, m;
    int **a;
} graf;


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

int getEdge(graf g, int x, int y){
    return g.a[x][y];
}

int bfs_minim(graf g, int a, int b, int vazut[]) {
    int dist[MAX];
    Queue q = initQueue();

    for (int i = 1; i <= g.n; i++)
        dist[i] = -1;

    vazut[a] = 1;
    dist[a] = 0;
    q = enqueue(q, a);

    while (!isEmptyQueue(q)) {
        int x = dequeue(&q);
        for (int y = 1; y <= g.n; y++) {
            if (g.a[x][y] && !vazut[y]) { 
                vazut[y] = 1;
                dist[y] = dist[x] + 1;
                q = enqueue(q, y);
                if (y == b)
                    return dist[y]; 
            }
        }
    }
    return -1; // Dacă nu există drum de la `a` la `b`
}

int main(){
    int n, x, y;
    scanf("%d", &n);
    graf g = initGraf(g,n);

    while(scanf("%d%d", &x, &y) == 2)
        g = insertEdge(g, x, y);

    printf("Distanțele minime de la nodul 1:\n");
    
    for (int b = 2; b <= n; b++) {
        int vazut[MAX] = {0}; // Reinițializăm vizitarea pentru fiecare nod
        int rezultat = bfs_minim(g, 1, b, vazut);
        
        if (rezultat == -1)
            printf("Nu există drum între 1 și %d\n", b);
        else 
            printf("Drumul minim de la 1 la %d are lungimea %d\n", b, rezultat);
    }

    return 0;
}
