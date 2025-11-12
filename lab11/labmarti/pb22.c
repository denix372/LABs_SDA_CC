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
    PNod a[MAX]; // Listele de adiacență (nodurile sunt numerotate de la 1 la n)
} Graf;

// Structură pentru nodurile din heap
typedef struct {
    int node; // id-ul nodului
    int cost; // costul (cheia) asociat nodului
} HeapNode;

// Funcție de swap pentru nodurile din heap (actualizează și vectorul poz)
void swapHeap(HeapNode heap[], int i, int j, int poz[]) {
    HeapNode temp = heap[i];
    heap[i] = heap[j];
    heap[j] = temp;
    // Actualizăm pozițiile nodurilor în vectorul de poziții
    poz[heap[i].node] = i;
    poz[heap[j].node] = j;
}

// Funcție de sift-up pentru heap (actualizează vectorul poz)
void siftUp(HeapNode heap[], int i, int poz[]) {
    while(i > 1 && heap[i].cost < heap[i/2].cost) {
        swapHeap(heap, i, i/2, poz);
        i = i/2;
    }
}

// Funcție de sift-down pentru heap (nu este folosită în Prim pentru că cheile scad doar)
void siftDown(HeapNode heap[], int i, int heapSize, int poz[]) {
    int smallest = i;
    while (1) {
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

// Inserare în heap (heap-ul este păstrat ca heap minim în vectorul heap[1..heapSize])
void insertHeap(HeapNode heap[], int *heapSize, int node, int cost, int poz[]) {
    (*heapSize)++;
    heap[*heapSize].node = node;
    heap[*heapSize].cost = cost;
    poz[node] = *heapSize;
    siftUp(heap, *heapSize, poz);
}

// Funcție update: dacă nodul este deja în heap, îi actualizează cheia (de scăzut) și face sift-up
void updateHeap(HeapNode heap[], int heapSize, int node, int newCost, int poz[]) {
    int i = poz[node];
    if(i == -1) return; // dacă nodul nu se află în heap
    heap[i].cost = newCost;
    siftUp(heap, i, poz);
}

// Extragerea elementului minim din heap
int extractMin(HeapNode heap[], int *heapSize, int poz[]) {
    int minNode = heap[1].node;
    // Actualizăm vectorul de poziții: setăm nodul extras ca "inexistent" în heap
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

// Inserare muchie neorientată x-y cu cost c
Graf insertEdge(Graf g, int x, int y, int c) {
    PNod nou = (PNod)malloc(sizeof(Nod));
    nou->val = y;
    nou->cost = c;
    nou->next = g.a[x];
    g.a[x] = nou;

    // Pentru grafuri neorientate inserăm și invers
    nou = (PNod)malloc(sizeof(Nod));
    nou->val = x;
    nou->cost = c;
    nou->next = g.a[y];
    g.a[y] = nou;

    return g;
}

// Algoritmul lui Prim cu Heap (simulăm heap Fibonacci)
void prim(Graf g) {
    int d[MAX], p[MAX], poz[MAX];  
    int inMST[MAX] = {0};  
    HeapNode heap[MAX];
    int heapSize = 0;
    int totalCost = 0;

    // Inițializare: toate costurile la INF, părinții la -1, nodurile nu sunt în heap (poziție -1)
    for (int i = 1; i <= g.n; i++) {
        d[i] = INF;
        p[i] = -1;
        poz[i] = -1;
    }

    d[1] = 0;  // pornim de la nodul 1; acesta are cost 0 către el însuși
    insertHeap(heap, &heapSize, 1, d[1], poz);

    // Parcurgem heap-ul până este vid
    while (heapSize > 0) {
        int x = extractMin(heap, &heapSize, poz);
        inMST[x] = 1;  // Marcam nodul ca inclus în MST
        totalCost += d[x];

        // Dacă x nu este sursa, se adaugă muchia (p[x], x) în arbore (aici afișăm direct)
        if (p[x] != -1) {
            printf("%d - %d : %d\n", p[x], x, d[x]);
        }

        // Pentru fiecare vecin al nodului x
        for (PNod v = g.a[x]; v != NULL; v = v->next) {
            int y = v->val;
            int cost_xy = v->cost;
            // Dacă y nu este în MST și muchia (x, y) este mai bună decât valoarea actuală
            if (!inMST[y] && cost_xy < d[y]) {
                d[y] = cost_xy;
                p[y] = x;
                // Dacă y nu a fost încă introdus în heap
                if (poz[y] == -1) {
                    insertHeap(heap, &heapSize, y, d[y], poz);
                } else {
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

    // Citire muchii: fiecare linie conține x, y, c
    while (scanf("%d%d%d", &x, &y, &c) == 3)
        g = insertEdge(g, x, y, c);

    prim(g);  // Aplicăm algoritmul lui Prim cu "heap Fibonacci"

    return 0;
}
