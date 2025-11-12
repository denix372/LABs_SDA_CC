#include <stdio.h>
#include <stdlib.h>

#define M 100  // Dimensiunea maximă a grafului

// Reprezentare prin matrice de adiacență
typedef struct {
    int n, m;
    int **a;  // Matrice de adiacență
} GrafM;

GrafM initGraphM(GrafM g, int n) {
    int i;
    g.n = n;
    g.m = 0;
    g.a = (int **)malloc((n + 1) * sizeof(int *));
    for (i = 1; i <= n; i++)
        g.a[i] = (int *)calloc((n + 1), sizeof(int));
    return g;
}

GrafM insertEdgeM(GrafM g, int x, int y) {
    g.a[x][y] = 1;
    g.m++;
    return g;
}

void DFS_M(GrafM g, int start, int *visited) {
    visited[start] = 1;
    printf("%d ", start);
    for (int i = 1; i <= g.n; i++) {
        if (g.a[start][i] && !visited[i]) {
            DFS_M(g, i, visited);
        }
    }
}

void BFS_M(GrafM g, int start) {
    int *visited = (int *)calloc(g.n + 1, sizeof(int));
    int *queue = (int *)malloc((g.n + 1) * sizeof(int));
    int front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    while (front < rear) {
        int node = queue[front++];
        printf("%d ", node);
        for (int i = 1; i <= g.n; i++) {
            if (g.a[node][i] && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }

    free(visited);
    free(queue);
}

//-----------------------------------------------------------------------------

// Reprezentare prin liste de adiacență
typedef struct nod {
    int val;
    struct nod *next;
} Nod, *PNod;

typedef struct {
    int n;
    PNod a[M];
} GrafL;

GrafL initGraphL(GrafL g, int n) {
    int i;
    g.n = n;
    for (i = 1; i <= n; i++)
        g.a[i] = NULL;
    return g;
}

GrafL insertEdgeL(GrafL g, int x, int y) {
    PNod nou = (PNod)malloc(sizeof(Nod));
    nou->val = y;
    nou->next = g.a[x];
    g.a[x] = nou;
    return g;
}

void DFS_L(GrafL g, int start, int *visited) {
    visited[start] = 1;
    printf("%d ", start);
    PNod p;
    for (p = g.a[start]; p != NULL; p = p->next) {
        if (!visited[p->val]) {
            DFS_L(g, p->val, visited);
        }
    }
}

void BFS_L(GrafL g, int start) {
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
    printf("Reprezentare prin matrice de adiacență:\n");
    GrafM gm = initGraphM(gm, 7);
    gm = insertEdgeM(gm, 1, 2);
    gm = insertEdgeM(gm, 1, 3);
    gm = insertEdgeM(gm, 2, 4);
    gm = insertEdgeM(gm, 2, 5);
    gm = insertEdgeM(gm, 3, 6);
    gm = insertEdgeM(gm, 3, 7);

    printf("Parcurgerea DFS: ");
    int *visitedM = (int *)calloc(gm.n + 1, sizeof(int));
    DFS_M(gm, 1, visitedM);
    printf("\n");

    printf("Parcurgerea BFS: ");
    BFS_M(gm, 1);
    printf("\n");

    free(visitedM);
    
    //-------------------------------------------

    printf("\nReprezentare prin liste de adiacență:\n");
    GrafL gl = initGraphL(gl, 7);
    gl = insertEdgeL(gl, 1, 2);
    gl = insertEdgeL(gl, 1, 3);
    gl = insertEdgeL(gl, 2, 4);
    gl = insertEdgeL(gl, 2, 5);
    gl = insertEdgeL(gl, 3, 6);
    gl = insertEdgeL(gl, 3, 7);

    printf("Parcurgerea DFS: ");
    int *visitedL = (int *)calloc(gl.n + 1, sizeof(int));
    DFS_L(gl, 1, visitedL);
    printf("\n");

    printf("Parcurgerea BFS: ");
    BFS_L(gl, 1);
    printf("\n");

    free(visitedL);
    return 0;
}
