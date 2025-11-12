#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_NODES 100

int graf[MAX_NODES][MAX_NODES], n;
bool vizitat[MAX_NODES];

void dfs(int nod) {
    vizitat[nod] = true;
    for (int i = 0; i < n; i++)
        if (graf[nod][i] && !vizitat[i])
            dfs(i);
}

bool esteArbore() {
    int indegree[MAX_NODES] = {0}, edges = 0, root = -1;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if (graf[i][j]) { indegree[j]++; edges++; }

    if (edges != n - 1) return false;

    for (int i = 0; i < n; i++) {
        if (indegree[i] == 0) {
            if (root == -1) root = i;
            else return false;
        } else if (indegree[i] != 1) return false;
    }

    for (int i = 0; i < n; i++) vizitat[i] = false;
    dfs(root);

    for (int i = 0; i < n; i++)
        if (!vizitat[i]) return false;

    return true;
}

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            scanf("%d", &graf[i][j]);

    printf(esteArbore() ? "Este Arbore\n" : "Nu este arbore\n");
    return 0;
}
