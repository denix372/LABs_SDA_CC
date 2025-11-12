#include <stdio.h>
#include <stdlib.h>

#define M 100  // Dimensiunea maximă a grafului

typedef struct nod {
    int val;
    struct nod *next;
} Nod, *PNod;

typedef struct graf {
    int n;
    PNod a[M];
} Graf;

Graf initGraph(Graf g, int n) {
    int i;
    g.n = n;
    for (i = 1; i <= n; i++)
        g.a[i] = NULL;
    return g;
}

Graf insertEdge(Graf g, int x, int y) {
    PNod nou = (PNod)malloc(sizeof(Nod));
    nou->val = y;
    nou->next = g.a[x];
    g.a[x] = nou;
    return g;
}

void DFS(Graf g, int start, int *visited) {
    visited[start] = 1;
    printf("%d ", start);

    PNod p;
    for (p = g.a[start]; p != NULL; p = p->next) {
        if (!visited[p->val]) {
            DFS(g, p->val, visited);
        }
    }
}

void BFS(Graf g, int start) {
    int *visited = (int *)calloc(g.n + 1, sizeof(int));
    int *queue = (int *)malloc((g.n + 1) * sizeof(int));
    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        int node = queue[front++];
        printf("%d ", node);

        PNod p;
        for (p = g.a[node]; p != NULL; p = p->next) {
            if (!visited[p->val]) {
                visited[p->val] = 1;
                queue[rear++] = p->val;
            }
        }
    }

    free(visited);
    free(queue);
}

int main() {
    Graf g;
    g = initGraph(g, 7);

    // Structura grafului:
    // 1 -> {2, 3}
    // 2 -> {4, 5}
    // 3 -> {6, 7}
    g = insertEdge(g, 1, 2);
    g = insertEdge(g, 1, 3);
    g = insertEdge(g, 2, 4);
    g = insertEdge(g, 2, 5);
    g = insertEdge(g, 3, 6);
    g = insertEdge(g, 3, 7);

    printf("Parcurgerea DFS: ");
    int *visited = (int *)calloc(g.n + 1, sizeof(int));
    DFS(g, 1, visited);
    printf("\n");

    printf("Parcurgerea BFS: ");
    BFS(g, 1);
    printf("\n");

    free(visited);
    return 0;
}
