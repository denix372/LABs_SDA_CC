#include <stdio.h>
#include <stdlib.h>

#define M 100  // Dimensiunea maximă a grafului

typedef struct nod {
    int val;
    struct nod *next;
} Nod, *PNod;

typedef struct {
    int n;
    PNod a[M];
} Graf;

// Inițializare graf
Graf initGraph(Graf g, int n) {
    int i;
    g.n = n;
    for (i = 1; i <= n; i++)
        g.a[i] = NULL;
    return g;
}

// Adăugare muchie x → y
Graf insertEdge(Graf g, int x, int y) {
    PNod nou = (PNod)malloc(sizeof(Nod));
    nou->val = y;
    nou->next = g.a[x];
    g.a[x] = nou;
    return g;
}

// DFS pentru stivuire (prima parcurgere)
void DFS(Graf g, int start, int *visited, int *stack, int *top) {
    visited[start] = 1;
    PNod p;
    for (p = g.a[start]; p != NULL; p = p->next) {
        if (!visited[p->val]) {
            DFS(g, p->val, visited, stack, top);
        }
    }
    stack[(*top)++] = start;  // Salvăm ordinea de finalizare
}

// Crearea grafului transpus (inversăm arcele)
Graf transposeGraph(Graf g) {
    Graf gt = initGraph(gt, g.n);
    int i;
    for (i = 1; i <= g.n; i++) {
        PNod p;
        for (p = g.a[i]; p != NULL; p = p->next) {
            gt = insertEdge(gt, p->val, i);  // Inversăm direcția muchiei
        }
    }
    return gt;
}

// DFS pe graful transpus pentru SCC
void DFS_SCC(Graf g, int start, int *visited) {
    visited[start] = 1;
    printf("%d ", start);
    PNod p;
    for (p = g.a[start]; p != NULL; p = p->next) {
        if (!visited[p->val]) {
            DFS_SCC(g, p->val, visited);
        }
    }
}


// Implementarea Kosaraju pentru SCC
void kosaraju(Graf g) {
    int *visited = calloc(g.n + 1, sizeof(int));
    int *stack = malloc((g.n + 1) * sizeof(int));
    int top = 0;

    // Prima parcurgere DFS - stocăm ordinea de finalizare
    for (int i = 1; i <= g.n; i++) 
        if (!visited[i]) 
            DFS(g, i, visited, stack, &top);

    // Creăm graful transpus
    Graf gt = transposeGraph(g);
    for (int i = 1; i <= g.n; i++)
        visited[i] = 0;

    // A doua parcurgere DFS în ordinea descrescătoare a stivei
    printf("Componentele tare conexe:\n");
    for (int i = top - 1; i >= 0; i--) {
        if (!visited[stack[i]]) {
            DFS_SCC(gt, stack[i], visited);
            printf("\n");
        }
    }

    free(stack);
    free(visited);
}

// Testare Kosaraju pe graf cu liste de adiacență
int main() {
    Graf g = initGraph(g, 7);
    g = insertEdge(g, 1, 2);
    g = insertEdge(g, 2, 3);
    g = insertEdge(g, 3, 1);
    g = insertEdge(g, 3, 4);
    g = insertEdge(g, 4, 5);
    g = insertEdge(g, 5, 6);
    g = insertEdge(g, 6, 4);
    g = insertEdge(g, 6, 7);

    kosaraju(g);

    return 0;
}
