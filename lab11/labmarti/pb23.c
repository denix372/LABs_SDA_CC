#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX 100
#define INF 99999

/*********************/
/* Structuri pentru graf (liste de adiacență) */
typedef struct nod {
    int val, cost;
    struct nod *next;
} Nod, *PNod;

typedef struct {
    int n;
    PNod a[MAX+1];  // Nodurile sunt numerotate de la 1 la n
} Graf;

Graf initGraph(int n) {
    Graf g;
    g.n = n;
    for (int i = 1; i <= n; i++)
        g.a[i] = NULL;
    return g;
}

Graf insertEdge(Graf g, int x, int y, int c) {
    // Pentru grafuri neorientate, inserăm muchia în ambele sensuri.
    PNod nou = (PNod)malloc(sizeof(Nod));
    nou->val = y;
    nou->cost = c;
    nou->next = g.a[x];
    g.a[x] = nou;
    
    nou = (PNod)malloc(sizeof(Nod));
    nou->val = x;
    nou->cost = c;
    nou->next = g.a[y];
    g.a[y] = nou;
    
    return g;
}

/*********************/
/* Implementare Fibonacci Heap */
/* Structură pentru nodul din Heap Fibonacci */
typedef struct FibNode {
    int node;       // Id-ul nodului (a se asocia cu nodurile grafului)
    int key;        // Cheia (costul curent minim pentru conectare)
    int degree;     // Numărul de copii
    int mark;       // Flag pentru cascading cut
    struct FibNode* parent;
    struct FibNode* child;
    struct FibNode* left;
    struct FibNode* right;
} FibNode;

/* Structură pentru Heap Fibonacci */
typedef struct FibHeap {
    FibNode* min;  // Nodul cu cheia minimă din heap
    int n;         // Numărul total de noduri din heap
} FibHeap;

/* Creează un nou nod Fibonacci */
FibNode* createFibNode(int node, int key) {
    FibNode* x = (FibNode*)malloc(sizeof(FibNode));
    x->node = node;
    x->key = key;
    x->degree = 0;
    x->mark = 0;
    x->parent = NULL;
    x->child = NULL;
    x->left = x;
    x->right = x;
    return x;
}

/* Creează un heap Fibonacci gol */
FibHeap* createFibHeap() {
    FibHeap* H = (FibHeap*)malloc(sizeof(FibHeap));
    H->min = NULL;
    H->n = 0;
    return H;
}

/* Inserare nod în heap Fibonacci: adaugă x în lista de rădăcini */
void fibHeapInsert(FibHeap* H, FibNode* x) {
    if (H->min == NULL) {
        H->min = x;
    } else {
        // Inserăm x în lista circulară a rădăcinilor
        x->left = H->min;
        x->right = H->min->right;
        H->min->right->left = x;
        H->min->right = x;
        if (x->key < H->min->key)
            H->min = x;
    }
    H->n++;
}

/* Leagă nodul y ca fiind copilul lui x */
void fibHeapLink(FibHeap* H, FibNode* y, FibNode* x) {
    // Eliminăm y din lista de rădăcini:
    y->left->right = y->right;
    y->right->left = y->left;
    // Facem y copil al lui x:
    y->parent = x;
    if (x->child == NULL) {
        x->child = y;
        y->left = y;
        y->right = y;
    } else {
        y->left = x->child;
        y->right = x->child->right;
        x->child->right->left = y;
        x->child->right = y;
    }
    x->degree++;
    y->mark = 0;
}

/* Funcția de consolidare: rearanjează lista de rădăcini pentru a îmbina arborele */
void consolidate(FibHeap* H) {
    int D = 45; // Estimare a numărului maxim de grade (logaritmic în n)
    FibNode** A = (FibNode**)calloc(D, sizeof(FibNode*));
    if (!A) exit(1);
    
    // Colectăm toate nodurile din lista de rădăcini
    int numRoots = 0;
    FibNode* w = H->min;
    if (w != NULL) {
        FibNode* temp = w;
        do {
            numRoots++;
            temp = temp->right;
        } while(temp != H->min);
    }
    
    FibNode** rootList = (FibNode**)malloc(numRoots * sizeof(FibNode*));
    int j = 0;
    if (H->min != NULL) {
        FibNode* temp = H->min;
        do {
            rootList[j++] = temp;
            temp = temp->right;
        } while(temp != H->min);
    }
    
    for (int i = 0; i < numRoots; i++) {
        FibNode* x = rootList[i];
        int d = x->degree;
        while (A[d] != NULL) {
            FibNode* y = A[d];
            if (x->key > y->key) {
                FibNode* temp = x;
                x = y;
                y = temp;
            }
            fibHeapLink(H, y, x);
            A[d] = NULL;
            d++;
        }
        A[d] = x;
    }
    free(rootList);
    
    H->min = NULL;
    for (int i = 0; i < D; i++) {
        if (A[i] != NULL) {
            if (H->min == NULL) {
                A[i]->left = A[i];
                A[i]->right = A[i];
                H->min = A[i];
            } else {
                A[i]->left = H->min;
                A[i]->right = H->min->right;
                H->min->right->left = A[i];
                H->min->right = A[i];
                if (A[i]->key < H->min->key)
                    H->min = A[i];
            }
        }
    }
    free(A);
}

/* Extrage nodul cu cheia minimă din heap Fibonacci */
FibNode* fibHeapExtractMin(FibHeap* H) {
    FibNode* z = H->min;
    if (z != NULL) {
        // Adaugă copii lui z în lista de rădăcini
        if (z->child != NULL) {
            FibNode* x = z->child;
            int numChild = 0;
            FibNode* temp = x;
            do { numChild++; temp = temp->right; } while (temp != x);
            for (int i = 0; i < numChild; i++) {
                FibNode* next = x->right;
                // Scoate x din lista de copii
                x->left->right = x->right;
                x->right->left = x->left;
                // Adaugă x în lista de rădăcini
                x->parent = NULL;
                x->left = H->min;
                x->right = H->min->right;
                H->min->right->left = x;
                H->min->right = x;
                x = next;
            }
        }
        // Elimină z din lista de rădăcini
        z->left->right = z->right;
        z->right->left = z->left;
        if (z == z->right) {
            H->min = NULL;
        } else {
            H->min = z->right;
            consolidate(H);
        }
        H->n--;
    }
    return z;
}

/* Tăierea nodului x din lista copil a lui y și adăugarea lui în lista de rădăcini */
void fibHeapCut(FibHeap* H, FibNode* x, FibNode* y) {
    if (x->right == x) {
        y->child = NULL;
    } else {
        x->right->left = x->left;
        x->left->right = x->right;
        if (y->child == x)
            y->child = x->right;
    }
    y->degree--;
    // Adaugă x în lista de rădăcini
    x->parent = NULL;
    x->left = H->min;
    x->right = H->min->right;
    H->min->right->left = x;
    H->min->right = x;
    x->mark = 0;
}

/* Operaţia de cascading cut */
void cascadingCut(FibHeap* H, FibNode* y) {
    FibNode* z = y->parent;
    if (z != NULL) {
        if (y->mark == 0)
            y->mark = 1;
        else {
            fibHeapCut(H, y, z);
            cascadingCut(H, z);
        }
    }
}

/* Operaţia decrease_key */
void fibHeapDecreaseKey(FibHeap* H, FibNode* x, int k) {
    if (k > x->key) {
        printf("New key is greater than current key\n");
        return;
    }
    x->key = k;
    FibNode* y = x->parent;
    if(y != NULL && x->key < y->key) {
        fibHeapCut(H, x, y);
        cascadingCut(H, y);
    }
    if(x->key < H->min->key)
        H->min = x;
}

/*********************/
/* Algoritmul lui Prim cu Heap Fibonacci */
/* Se presupune că graful este neorientat și reprezintat prin liste de adiacență.
   Fiecare nod are o cheie d[] (inițial INF, iar pentru nodul 1 d[1]=0),
   iar p[] reţine părinții.
   Pentru update rapid, se menține un vector nodePtr[] care reţine pointerul la nodul din heap pentru fiecare nod. */

void primFib(Graf g) {
    int d[MAX+1], p[MAX+1], inMST[MAX+1] = {0};
    FibNode* nodePtr[MAX+1] = {0};  // Pentru a putea face decrease_key
    for (int i = 1; i <= g.n; i++) {
        d[i] = INF;
        p[i] = -1;
        nodePtr[i] = NULL;
        inMST[i] = 0;
    }
    d[1] = 0;
    
    FibHeap* H = createFibHeap();
    // Introducem nodul 1 în heap
    nodePtr[1] = createFibNode(1, d[1]);
    fibHeapInsert(H, nodePtr[1]);
    
    int totalCost = 0;
    while (H->min != NULL) {
        FibNode* x = fibHeapExtractMin(H);
        int u = x->node;
        totalCost += d[u];
        inMST[u] = 1;
        if(p[u] != -1)
            printf("%d - %d : %d\n", p[u], u, d[u]);
        free(x); // Eliberăm nodul extras
        // Pentru fiecare vecin v al lui u:
        for (PNod v = g.a[u]; v != NULL; v = v->next) {
            int y = v->val;
            if(!inMST[y] && v->cost < d[y]) {
                d[y] = v->cost;
                p[y] = u;
                if(nodePtr[y] == NULL) {
                    nodePtr[y] = createFibNode(y, d[y]);
                    fibHeapInsert(H, nodePtr[y]);
                } else {
                    fibHeapDecreaseKey(H, nodePtr[y], d[y]);
                }
            }
        }
    }
    printf("Cost total al arborelui: %d\n", totalCost);
    free(H);
}

/*********************/
/* Funcția principală */
int main() {
    int n, x, y, c;
    scanf("%d", &n);
    Graf g = initGraph(n);
    while (scanf("%d%d%d", &x, &y, &c) == 3)
        g = insertEdge(g, x, y, c);
    primFib(g);
    return 0;
}
