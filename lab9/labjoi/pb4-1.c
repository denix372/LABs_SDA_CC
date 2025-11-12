#include <stdio.h>
#include <stdlib.h>

#define M 100  // Dimensiunea maximă a grafului

// Reprezentare prin matrice de adiacență
typedef struct {
    int n, m;
    int **a;  // Matrice de adiacență
} Graf;

Graf initGraph(Graf g, int n) {
    int i;
    g.n = n;
    g.m = 0;
    g.a = (int **)malloc((n + 1) * sizeof(int *));
    for (i = 1; i <= n; i++)
        g.a[i] = (int *)calloc((n + 1), sizeof(int));
    return g;
}

Graf insertEdge(Graf g, int x, int y) {
    g.a[x][y] = 1;
    g.m++;
    return g;
}

// Prima parcurgere DFS (stocăm ordinea nodurilor)
void DFS(Graf g, int start, int *visited, int *stack, int *top) {
    visited[start] = 1;
    for (int i = 1; i <= g.n; i++) 
        if (g.a[start][i] && !visited[i]) 
            DFS(g, i, visited, stack, top);
    stack[(*top)++] = start;  // Salvăm ordinea de terminare
}

// Transpunerea grafului (inversarea arcelor)
Graf transposeGraph(Graf g) {
    Graf gt = initGraph(gt, g.n);
    for (int i = 1; i <= g.n; i++)
        for (int j = 1; j <= g.n; j++)
            if (g.a[i][j])
                gt.a[j][i] = 1;  // Inversăm direcția muchiei
    return gt;
}

// A doua parcurgere DFS (detectăm componentele tare conexe)
void DFS_SCC(Graf g, int start, int *visited) {
    visited[start] = 1;
    printf("%d ", start);
    for (int i = 1; i <= g.n; i++) {
        if (g.a[start][i] && !visited[i]) {
            DFS_SCC(g, i, visited);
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
