#include <stdio.h>
#include <stdlib.h>
#define M 100
#define INF 999999

typedef struct nod {
    int val;
    int cost;
    struct nod *next;
}Nod, *PNod;

typedef struct graf {
    int n;
    Nod *a[M];
}Graf;

Graf initGraph(Graf g, int n) {
    int i;
    g.n = n;
    for(i = 1; i <= n; i++)
        g.a[i] = NULL;
    return g;
}

Graf insertEdge(Graf g, int x, int y, int cost) {
    PNod nou = malloc(sizeof(Nod));
    nou->val = y;
    nou->cost = cost;
    nou->next = g.a[x];
    g.a[x] = nou;
    return g;
}

int getEdge(Graf g, int x, int y) {
    Nod *p;
    for(p = g.a[x]; p!= NULL; p = p->next) 
        if(y == p->val)
            return p->cost;
    return INF;
}
void dijkstra(Graf g, int p[]) {
    int d[M], s[M] ={0};
    int dmin;
    int jmin, i, j;

    for (i = 2; i <= g.n; i++) {
        p[i] = 1;
        d[i] = getEdge(g, 1, i);
    }
    
    s[1] = 1;
    for (i = 2; i <= g.n; i++) {
        dmin = INF;
        for (j = 2; j <= g.n; j++)
            if (s[j] == 0 && dmin > d[j]) {
                dmin = d[j];
                jmin = j;
            }
        s[jmin] = 1;
        for (j = 2; j <= g.n; j++)
            if (d[j] > d[jmin] + getEdge(g, jmin, j)) {
                d[j] = d[jmin] + getEdge(g, jmin, j);
                p[j] = jmin;
            }
    }

    printf("\nDijkstra: Drumuri minime de la nodul 1:\n");
    for (i = 2; i <= g.n; i++){
        if(d[i] == INF)
            printf("Nodul %d: INF, pred = %d\n", i, p[i]);
        else
            printf("Nodul %d: dist = %d, pred = %d\n", i, d[i], p[i]);
    }    
}

void primMST(Graf g) {
    int i, u, v, MSTCost = 0;
    int *key = malloc((g.n + 1) * sizeof(int));
    int *parent = malloc((g.n + 1) * sizeof(int));
    int *inMST = malloc((g.n + 1) * sizeof(int));

    for (i = 1; i <= g.n; i++) {
        key[i] = INF;
        parent[i] = -1;
        inMST[i] = 0;
    }
    key[1] = 0;

    for (i = 1; i <= g.n; i++) {
        int mini = INF;
        for (v = 1; v <= g.n; v++) 
            if (!inMST[v] && key[v] < mini) {
                mini = key[v];
                u = v;
            }
        inMST[u] = 1;
        MSTCost += key[u];

        PNod p = g.a[u];
        while (p != NULL) {
            v = p->val;
            if (!inMST[v] && p->cost < key[v]) {
                key[v] = p->cost;
                parent[v] = u;
            }
            p = p->next;
        }
    }

    printf("\nPrim MST: \n");
    printf("Arcele: \n");
    for (i = 2; i <= g.n; i++) {
        if (parent[i] != -1)
            printf("%d - %d (cost %d)\n", parent[i], i, getEdge(g, parent[i], i));
    }
    printf("Costul total al MST-ului: %d\n", MSTCost);
    
    free(key); free(parent); free(inMST);
}

typedef int Item;
typedef struct {
    Item content;   // numărul vârfului
    int prior;      // valoarea cheii (distanța curentă de la sursă)
} ItemType;

typedef struct {
    long int maxHeapSize;
    long int size;
    ItemType *elem;
    int *pos;  // Vector auxiliar: pos[vertex] = indexul în heap
} PrQueue, *APrQueue;

// Inițializează coada de priorități cu dimensiunea maximă "maxSize"
void PQInit(APrQueue q, int maxSize) {
    q->size = 0;
    q->maxHeapSize = maxSize + 1;
    q->elem = malloc(q->maxHeapSize * sizeof(ItemType));
    q->pos = malloc((maxSize + 1) * sizeof(int)); // nodurile sunt de la 1 la maxSize
}

int PQEmpty(APrQueue q) {
    return q->size == 0;
}

// Funcție auxiliară pentru a reface heap-ul de sus în jos
void SiftUp(APrQueue q, int i) {
    while (i > 1 && q->elem[i].prior < q->elem[i / 2].prior) {
        // Actualizează vectorul "pos" pentru nodurile schimbate
        int tempPos = q->pos[q->elem[i].content];
        q->pos[q->elem[i].content] = q->pos[q->elem[i / 2].content];
        q->pos[q->elem[i / 2].content] = tempPos;
        // Efectuează schimbul
        ItemType temp = q->elem[i];
        q->elem[i] = q->elem[i / 2];
        q->elem[i / 2] = temp;
        i = i / 2;
    }
}

// Funcție auxiliară pentru a reface heap-ul de jos în sus
void SiftDown(APrQueue q, int k, int N) {
    int j;
    while (2 * k <= N) {
        j = 2 * k;
        if (j < N && q->elem[j].prior > q->elem[j + 1].prior)
            j++;
        if (q->elem[k].prior <= q->elem[j].prior)
            break;
        int tempPos = q->pos[q->elem[k].content];
        q->pos[q->elem[k].content] = q->pos[q->elem[j].content];
        q->pos[q->elem[j].content] = tempPos;
        ItemType temp = q->elem[k];
        q->elem[k] = q->elem[j];
        q->elem[j] = temp;
        k = j;
    }
}

// Inserează elementul x în heap
void Insert(APrQueue q, ItemType x) {
    if(q->size == q->maxHeapSize - 1) {
        printf("Eroare: heap plin\n");
        return;
    }
    q->elem[++(q->size)] = x;
    q->pos[x.content] = q->size;
    SiftUp(q, q->size);
}

// Extrage elementul minim (cu cea mai mică prioritate) din heap
ItemType ExtractMin(APrQueue q) {
    if(PQEmpty(q)) {
        printf("Eroare: heap gol\n");
        return (ItemType){-1, -1};
    }
    ItemType minElem = q->elem[1];
    q->elem[1] = q->elem[q->size];
    q->pos[q->elem[1].content] = 1;
    q->size--;
    SiftDown(q, 1, q->size);
    return minElem;
}

// Modifică prioritatea elementului aflat la poziția i în heap
void ChangePri(APrQueue q, int i, int new_p) {
    int old_p = q->elem[i].prior;
    q->elem[i].prior = new_p;
    if(new_p < old_p)
        SiftUp(q, i);
    else    
        SiftDown(q, i, q->size);
}

// Operația de decrease key folosită de Dijkstra pentru a actualiza distanța unui vârf
void decreaseKey(APrQueue q, int vertex, int newKey) {
    int i = q->pos[vertex];
    ChangePri(q, i, newKey);
}

// Implementarea algoritmului lui Dijkstra folosind heap binar (min-heap)
void dijkstraHeap(Graf g, int source) {
    int i, u, v;
    // d[i] va reține distanța minimă de la sursă până la i,
    // parent[i] va reține predecesorul lui i pe drumul de la sursă
    int *d = malloc((g.n + 1) * sizeof(int));
    int *parent = malloc((g.n + 1) * sizeof(int));
    
    // Inițializare: toate distanțele sunt INF și părinții -1
    for (i = 1; i <= g.n; i++) {
        d[i] = INF;
        parent[i] = -1;
    }
    d[source] = 0;  // distanța de la sursă la sine este 0

    // Inițializează coada de priorități și inserează toate nodurile
    PrQueue *pq = malloc(sizeof(PrQueue));
    PQInit(pq, g.n);
    for (i = 1; i <= g.n; i++) {
        ItemType item;
        item.content = i;
        item.prior = d[i];
        Insert(pq, item);
    }
    
    // Parcurge heap-ul până când acesta devine gol
    while (!PQEmpty(pq)) {
        // Extrage vârful cu distanța minimă curentă
        ItemType minItem = ExtractMin(pq);
        u = minItem.content;
        
        // Relaxăm toate muchiile incident la u
        PNod temp = g.a[u];
        while (temp != NULL) {
            v = temp->val;
            // Dacă v se află încă în PQ și se găsește un drum mai scurt
            if (pq->pos[v] != 0 && d[u] + temp->cost < d[v]) {
                d[v] = d[u] + temp->cost;
                parent[v] = u;
                decreaseKey(pq, v, d[v]);
            }
            temp = temp->next;
        }
    }
    
    // Afișează rezultatele: distanțele și predecesorii pe drumul de la sursă
    printf("\nDijkstra (Heap): Drumuri minime de la nodul %d:\n", source);
    for (i = 1; i <= g.n; i++) {
        if(i == source)
            continue;
        if(d[i] == INF)
            printf("Nodul %d: INF, pred = %d\n", i, parent[i]);
        else
            printf("Nodul %d: dist = %d, pred = %d\n", i, d[i], parent[i]);
    }
    
    // Eliberare memorie
    free(d);
    free(parent);
    free(pq->elem);
    free(pq->pos);
    free(pq);
}
void primMSTHeap(Graf g) {
    int i, u, v, MSTCost = 0;
    int *parent = malloc((g.n + 1) * sizeof(int));
    int *key = malloc((g.n + 1) * sizeof(int));
    
    // Inițializare: toate cheile sunt INF, iar părinții sunt -1
    for (i = 1; i <= g.n; i++) {
        key[i] = INF;
        parent[i] = -1;
    }
    key[1] = 0; // pornim de la vârful 1

    // Inițializare coadă de priorități cu capacitatea g.n
    PrQueue *pq = malloc(sizeof(PrQueue));
    PQInit(pq, g.n);

    // Inserăm toate vârfurile în heap cu cheia asociată
    for (i = 1; i <= g.n; i++) {
        ItemType item;
        item.content = i;
        item.prior = key[i];
        Insert(pq, item);
    }

    // Procesul principal: extragem din heap vârful cu cea mai mică cheie,
    // apoi actualizăm cheile vecinilor săi (operația de decrease key)
    while (!PQEmpty(pq)) {
        ItemType minItem = ExtractMin(pq);
        u = minItem.content;
        MSTCost += minItem.prior;  // adăugăm costul muchiei care l-a adus pe u în MST

        // Verificăm fiecare vecin al lui u
        PNod temp = g.a[u];
        while (temp != NULL) {
            v = temp->val;
            // Dacă v este încă în heap (verificat prin vectorul pos, unde pos[v] != 0) și se găsește o muchie mai mică
            if (pq->pos[v] != 0 && temp->cost < key[v]) {
                key[v] = temp->cost;
                parent[v] = u;
                decreaseKey(pq, v, temp->cost);
            }
            temp = temp->next;
        }
    }

    // Afișează arborele generat de Prim (MST)
    printf("\nPrim MST (Heap):\n");
    printf("Arcele:\n");
    for (i = 2; i <= g.n; i++) {
        if (parent[i] != -1)
            printf("%d - %d (cost %d)\n", parent[i], i, key[i]);
    }
    printf("Costul total al MST-ului: %d\n", MSTCost);

    // Eliberare memorie
    free(parent);
    free(key);
    free(pq->elem);
    free(pq->pos);
    free(pq);
}

int main() {
    Graf g;
    g = initGraph(g, 5);

    g = insertEdge(g, 1, 2, 3);
    g = insertEdge(g, 2, 1, 3);
    g = insertEdge(g, 1, 3, 4);
    g = insertEdge(g, 3, 1, 4);
    g = insertEdge(g, 2, 4, 5);
    g = insertEdge(g, 4, 2, 5);
    g = insertEdge(g, 3, 5, 6);
    g = insertEdge(g, 5, 3, 6);
    g = insertEdge(g, 5, 2, 6);
    g = insertEdge(g, 2, 5, 6);
    g = insertEdge(g, 4, 1, 2);
    g = insertEdge(g, 1, 4, 2);

    int p[M] = {0};
    dijkstra(g, p);
    dijkstraHeap(g, 1);
    primMST(g);
    primMSTHeap(g);
    
    return 0;
}