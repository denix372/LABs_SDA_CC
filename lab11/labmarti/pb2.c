#include <stdio.h>
#include <stdlib.h>

#define MAX 100
#define INF 99999

// Structură pentru nodul din lista de adiacență
typedef struct nod {
    int val, cost;
    struct nod *next;
} Nod, *PNod;

// Structură pentru graf (liste de adiacență)
typedef struct {
    int n;
    PNod a[MAX];  // Listele de adiacență; nodurile sunt numerotate de la 1 la n
} Graf;

// Structură pentru un nod din heap (folosit ca heap minim)
typedef struct {
    int node; // id-ul nodului
    int cost; // cheia: costul minim asociat nodului
} HeapNode;

// Funcție de swap pentru Heap; se actualizează și vectorul de poziții
void swapHeap(HeapNode heap[], int i, int j, int poz[]) {
    HeapNode temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;
    // Actualizăm pozițiile corespunzătoare
    poz[heap[i].node] = i;
    poz[heap[j].node] = j;
}

// Sift-up pentru a menține proprietatea de heap minim
void siftUp(HeapNode heap[], int i, int poz[]) {
    while (i > 1 && heap[i].cost < heap[i / 2].cost) {
        swapHeap(heap, i, i / 2, poz);
        i = i / 2;
    }
}

// Sift-down pentru a menține proprietatea de heap minim
void siftDown(HeapNode heap[], int i, int heapSize, int poz[]) {
    int smallest = i;
    while(1) {
        int left = 2 * i, right = 2 * i + 1;
        if (left <= heapSize && heap[left].cost < heap[smallest].cost)
            smallest = left;
        if (right <= heapSize && heap[right].cost < heap[smallest].cost)
            smallest = right;
        if (smallest != i) {
            swapHeap(heap, i, smallest, poz);
            i = smallest;
        } else {
            break;
        }
    }
}

// Inserare unui element în heap
void insertHeap(HeapNode heap[], int *heapSize, int node, int cost, int poz[]) {
    (*heapSize)++;
    heap[*heapSize].node = node;
    heap[*heapSize].cost = cost;
    poz[node] = *heapSize;
    siftUp(heap, *heapSize, poz);
}

// Decrease-Key: actualizează costul asociat unui nod deja din heap și face sift-up
void updateHeap(HeapNode heap[], int heapSize, int node, int newCost, int poz[]) {
    int i = poz[node];
    if (i == -1) return; // nodul nu se află în heap
    heap[i].cost = newCost;
    siftUp(heap, i, poz);
}

// Extragere element minim (nodul cu cost minim) din heap
int extractMin(HeapNode heap[], int *heapSize, int poz[]) {
    int minNode = heap[1].node;
    // Marcam că nodul extras nu se mai află în heap
    poz[minNode] = -1;
    heap[1] = heap[*heapSize];
    poz[heap[1].node] = 1;
    (*heapSize)--;
    siftDown(heap, 1, *heapSize, poz);
    return minNode;
}

// Inițializare graf cu liste de adiacență
Graf initGraph(int n) {
    Graf g;
    g.n = n;
    for (int i = 1; i <= n; i++)
        g.a[i] = NULL;
    return g;
}

// Inserare muchie neorientată x --- y cu cost c în graf
Graf insertEdge(Graf g, int x, int y, int c) {
    PNod nou = (PNod)malloc(sizeof(Nod));
    nou->val = y;
    nou->cost = c;
    nou->next = g.a[x];
    g.a[x] = nou;

    // Pentru graf neorientat, inserăm și invers
    nou = (PNod)malloc(sizeof(Nod));
    nou->val = x;
    nou->cost = c;
    nou->next = g.a[y];
    g.a[y] = nou;

    return g;
}

// Algoritmul lui Prim cu Heap (simulat ca heap Fibonacci, folosind un heap binar)
void prim(Graf g) {
    int d[MAX];    // Cheia (costul cel mai mic edge care leagă nodul de MST)
    int p[MAX];    // Părinții nodurilor în MST
    int poz[MAX];  // Poziția unui nod în heap; -1 dacă nu se află în heap
    int inMST[MAX] = {0}; // Flag: 1 dacă nodul este deja inclus în MST

    // Heap minim (1-indexat)
    HeapNode heap[MAX];
    int heapSize = 0;
    int totalCost = 0;

    // Inițializare: toate nodurile au cost INF, părinții -1, poz -1
    for (int i = 1; i <= g.n; i++) {
        d[i] = INF;
        p[i] = -1;
        poz[i] = -1;
    }
    // Pornim de la nodul 1: costul 0
    d[1] = 0;
    insertHeap(heap, &heapSize, 1, d[1], poz);

    // Cât timp mai avem noduri în heap
    while (heapSize > 0) {
        int x = extractMin(heap, &heapSize, poz);
        inMST[x] = 1;           // Adăugăm nodul x în MST
        totalCost += d[x];      // Acumulăm costul muchiei care l-a adus pe x
        if (p[x] != -1) {       // Dacă x nu e nodul sursă
            printf("%d - %d : %d\n", p[x], x, d[x]);
        }
        // Pentru fiecare vecin "v" al nodului x
        for (PNod v = g.a[x]; v != NULL; v = v->next) {
            int y = v->val;
            // Dacă y nu este deja în MST și costul edge (x,y) este mai mic
            if (!inMST[y] && v->cost < d[y]) {
                d[y] = v->cost;
                p[y] = x;
                // Dacă nodul y nu se află încă în heap, îl inserăm
                if (poz[y] == -1) {
                    insertHeap(heap, &heapSize, y, d[y], poz);
                } else {
                    // Altfel, actualizăm costul în heap
                    updateHeap(heap, heapSize, y, d[y], poz);
                }
            }
        }
    }

    printf("Cost total al arborelui: %d\n", totalCost);
}

int main() {
    int n, x, y, c;
    scanf("%d", &n);
    Graf g = initGraph(n);

    // Citim muchiile din input; formatul: x y c
    while (scanf("%d%d%d", &x, &y, &c) == 3)
        g = insertEdge(g, x, y, c);

    prim(g);  // Aplicăm algoritmul lui Prim cu heap (simulare Fibonacci)

    return 0;
}
