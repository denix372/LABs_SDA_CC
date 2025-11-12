#include <stdio.h>
#include <stdlib.h>
#define INF 99999
#define MAX 100

// Structură pentru graf cu matrice de adiacență
typedef struct {
    int n, m;
    int **cost;  // cost[i][j] reprezintă costul muchiei de la i la j
} Graf;

// Structură pentru elementele din heap
typedef struct {
    int node;
    int prior;  // Distanța minimă
} ItemType;

// Structură pentru heap (coada de priorități)
typedef struct {
    int maxHeapSize;
    int size;
    ItemType* elem;
} PrQueue, *APrQueue;

// Inițializare graf
Graf initGraph(int n) {
    Graf g;
    g.n = n;
    g.m = 0;
    g.cost = (int **)malloc((n + 1) * sizeof(int *));
    for (int i = 1; i <= n; i++) {
        g.cost[i] = (int *)malloc((n + 1) * sizeof(int));
        for (int j = 1; j <= n; j++)
            g.cost[i][j] = (i == j) ? 0 : INF;
    }
    return g;
}

// Inserare arc x->y cu cost
Graf insertEdge(Graf g, int x, int y, int c) {
    g.cost[x][y] = c;
    return g;
}

// Coada de priorități – inițializare
void PQInit(APrQueue q, int maxSize) {
    q->size = 0;
    q->maxHeapSize = maxSize + 1;
    q->elem = (ItemType*)malloc((q->maxHeapSize) * sizeof(ItemType));
}

// Verifică dacă coada de priorități e goală
int PQEmpty(APrQueue q) {
    return q->size == 0;
}

// Inserare în coada de priorități
void Insert(APrQueue q, ItemType x) {
    if (q->size == q->maxHeapSize)
        exit(1);
    ++(q->size);
    q->elem[q->size] = x;
    int i = q->size;
    
    while (i > 1 && q->elem[i].prior < q->elem[i / 2].prior) {  // Min-Heap
        ItemType temp = q->elem[i];
        q->elem[i] = q->elem[i / 2];
        q->elem[i / 2] = temp;
        i = i / 2;
    }
}

// Extragere nod cu distanța minimă
ItemType ExtractMin(APrQueue q) {
    if (PQEmpty(q)) {
        exit(1);
    }
    ItemType minItem = q->elem[1];
    q->elem[1] = q->elem[q->size--];
    
    int i = 1;
    while (2 * i <= q->size) {  // Min-Heap Sift Down
        int j = 2 * i;
        if (j < q->size && q->elem[j].prior > q->elem[j + 1].prior)
            j++;
        if (q->elem[i].prior < q->elem[j].prior)
            break;
        ItemType temp = q->elem[i];
        q->elem[i] = q->elem[j];
        q->elem[j] = temp;
        i = j;
    }
    
    return minItem;
}

// Algoritmul Dijkstra cu heap-uri
void dijkstra(Graf g, int start) {
    int d[MAX];  // Vector de distanțe minime
    int s[MAX] = {0};  // Vector de noduri vizitate
    APrQueue heap = (APrQueue)malloc(sizeof(PrQueue));

    // Inițializare coadă de priorități
    PQInit(heap, g.n);

    for (int i = 1; i <= g.n; i++)
        d[i] = INF;
    
    d[start] = 0;
    Insert(heap, (ItemType){start, 0});

    while (!PQEmpty(heap)) {
        ItemType minNode = ExtractMin(heap);
        int jmin = minNode.node;

        s[jmin] = 1;  // Marcăm nodul ca vizitat

        // Relaxăm drumurile pentru vecinii nodului extras
        for (int k = 1; k <= g.n; k++) {
            if (!s[k] && g.cost[jmin][k] < INF) {
                if (d[k] > d[jmin] + g.cost[jmin][k]) {
                    d[k] = d[jmin] + g.cost[jmin][k];
                    Insert(heap, (ItemType){k, d[k]});
                }
            }
        }
    }

    // Afișăm rezultatele
    printf("Distanțe minime de la nodul %d:\n", start);
    for (int i = 1; i <= g.n; i++) {
        if (d[i] == INF)
            printf("Nodul %d nu este accesibil\n", i);
        else
            printf("Nodul %d -> Distanța minimă: %d\n", i, d[i]);
    }

    free(heap->elem);
    free(heap);
}

int main() {
    int n, x, y, c, start;
    scanf("%d%d", &n, &start);
    Graf g = initGraph(n);

    while (scanf("%d%d%d", &x, &y, &c) == 3)
        g = insertEdge(g, x, y, c);

    dijkstra(g, start);  

    return 0;
}
