#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

#define MAX_NODES 100
#define INF 999999

typedef struct Node {
    int dest, cost;
    struct Node* next;
} Node;

typedef struct Graph {
    int V;
    Node* adj[MAX_NODES];
} Graph;

// 🔹 Inițializare graf
Graph* initGraph(int V) {
    Graph* g = (Graph*)malloc(sizeof(Graph));
    g->V = V;
    for (int i = 1; i <= V; i++)
        g->adj[i] = NULL;
    return g;
}

// 🔹 Adăugare muchie cu cost
void addEdge(Graph* g, int src, int dest, int cost) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->dest = dest;
    newNode->cost = cost;
    newNode->next = g->adj[src];
    g->adj[src] = newNode;

    newNode = (Node*)malloc(sizeof(Node));
    newNode->dest = src;
    newNode->cost = cost;
    newNode->next = g->adj[dest];
    g->adj[dest] = newNode;
}

// 🔹 Algoritmul lui Prim
void prim(Graph* g) {
    int parent[MAX_NODES], key[MAX_NODES], inMST[MAX_NODES];

    for (int i = 1; i <= g->V; i++) {
        key[i] = INF;
        inMST[i] = 0;
    }

    key[1] = 0;
    parent[1] = -1;

    for (int count = 1; count < g->V; count++) {
        int minKey = INF, minIndex;

        for (int v = 1; v <= g->V; v++) {
            if (!inMST[v] && key[v] < minKey) {
                minKey = key[v];
                minIndex = v;
            }
        }

        inMST[minIndex] = 1;

        Node* temp = g->adj[minIndex];
        while (temp) {
            int v = temp->dest;
            if (!inMST[v] && temp->cost < key[v]) {
                parent[v] = minIndex;
                key[v] = temp->cost;
            }
            temp = temp->next;
        }
    }

    printf("Muchiile din arborele de acoperire minim:\n");
    for (int i = 2; i <= g->V; i++) {
        printf("%d - %d (cost: %d)\n", parent[i], i, key[i]);
    }
}

// 🔹 Citire graf din fișier
Graph* readGraph(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Eroare la deschiderea fișierului!\n");
        exit(1);
    }

    int V, E;
    fscanf(file, "%d %d", &V, &E);
    Graph* g = initGraph(V);

    for (int i = 0; i < E; i++) {
        int src, dest, cost;
        fscanf(file, "%d %d %d", &src, &dest, &cost);
        addEdge(g, src, dest, cost);
    }

    fclose(file);
    return g;
}

// 🔹 Eliberare memorie
void freeGraph(Graph* g) {
    for (int i = 1; i <= g->V; i++) {
        Node* temp = g->adj[i];
        while (temp) {
            Node* next = temp->next;
            free(temp);
            temp = next;
        }
    }
    free(g);
}

int main() {
    Graph* g = readGraph("graf.in");
    prim(g);
    freeGraph(g);
    return 0;
}
