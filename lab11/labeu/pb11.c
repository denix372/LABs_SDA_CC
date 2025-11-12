#include <stdio.h>
#include <stdlib.h>

#define INF 99999
#define MAX 100

// Structură pentru lista de adiacență
typedef struct nod {
    int val, cost;
    struct nod *next;
} Nod, *PNod;

// Structură pentru graf (liste de adiacență)
typedef struct {
    int n;
    PNod a[MAX];  // Listele de adiacență pentru fiecare nod
} Graf;

// Inițializare graf cu liste de adiacență
Graf initGraph(int n) {
    Graf g;
    g.n = n;
    for (int i = 1; i <= n; i++)
        g.a[i] = NULL;  // Liste vide inițial
    return g;
}

// Inserare arc x->y cu cost
Graf insertEdge(Graf g, int x, int y, int c) {
    PNod nou = (PNod)malloc(sizeof(Nod));
    nou->val = y;
    nou->cost = c;
    nou->next = g.a[x];
    g.a[x] = nou;
    return g;
}

// Funcție getEdge() compatibilă cu liste de adiacență
int getEdge(Graf g, int x, int y) {
    PNod p;
    for (p = g.a[x]; p != NULL; p = p->next)
        if (p->val == y)
            return p->cost;
    return INF;  // Dacă nu există muchia (x, y), returnăm INF
}

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
void dijkstra(Graf g, int start) {
    int d[MAX], s[MAX] = {0};  // Vector de distanțe și vector de vizitat
    int dmin, jmin, i, j, k;

    // Inițializare distanțe
    for (i = 1; i <= g.n; i++)
        d[i] = getEdge(g, start, i);
    d[start] = 0;
    s[start] = 1;  // Marcăm nodul de start ca vizitat
    
    for (i = 1; i < g.n; i++) {  // Procesăm n-1 noduri
        dmin = INF;  // Căutăm nodul cu distanța minimă
        for (j = 1; j <= g.n; j++)
            if (!s[j] && d[j] < dmin) {
                dmin = d[j];
                jmin = j;
            }
        
        s[jmin] = 1;  // Marcăm nodul selectat ca vizitat
        
        // Actualizăm distanțele către vecinii săi
        for (k = 1; k <= g.n; k++)
            if (d[k] > d[jmin] + getEdge(g, jmin, k)) 
                d[k] = d[jmin] + getEdge(g, jmin, k);
            
    }
    
    // Afișăm rezultatul
    printf("Distanțe minime de la nodul %d:\n", start);
    for (i = 1; i <= g.n; i++) {
        if (d[i] == INF)
            printf("Nodul %d nu este accesibil\n", i);
        else
            printf("Nodul %d -> Distanța minimă: %d\n", i, d[i]);
    }
}
//-----------------------------------------------------------------------------

int main() {
    int n, x, y, c, start;
    scanf("%d%d", &n, &start);
    Graf g = initGraph(n);

    // Citim arcele și costurile lor
    while (scanf("%d%d%d", &x, &y, &c) == 3)
        g = insertEdge(g, x, y, c);

    dijkstra(g, start);  // Aplicăm Dijkstra de la nodul start

    return 0;
}
