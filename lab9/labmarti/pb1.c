#include <stdio.h>
#include <stdlib.h>

#define MAX_NODES 1000

typedef struct node {
    int val;
    struct node* next;
} node;

typedef struct graph {
    int nr_nodes;
    node** neighbours;
} graph;

typedef struct queue {
    int items[MAX_NODES];
    int front, rear;
} queue;

// Funcție pentru inițializarea grafului
graph* createGraph(int nr_nodes) {
    graph* g = (graph*)malloc(sizeof(graph));
    g->nr_nodes = nr_nodes;
    g->neighbours = (node**)malloc((nr_nodes+1) * sizeof(node*));

    for (int i = 0; i <= nr_nodes; i++)
        g->neighbours[i] = NULL;
    return g;
}

// Funcție pentru adăugarea unei muchii între două noduri
void addEdge(graph* g, int src, int dest) {
    node* newNode = (node*)malloc(sizeof(node));
    newNode->val = dest;
    newNode->next = g->neighbours[src];
    g->neighbours[src] = newNode;

    // Pentru graf neorientat, adăugăm și invers
    newNode = (node*)malloc(sizeof(node));
    newNode->val = src;
    newNode->next = g->neighbours[dest];
    g->neighbours[dest] = newNode;
}

// Funcție pentru citirea grafului din fișier
graph* readGraph(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        printf("Eroare la deschiderea fișierului!\n");
        return NULL;
    }

    int n, m;
    fscanf(file, "%d %d", &n, &m);
    graph* g = createGraph(n);

    for (int i = 0; i < m; i++) {
        int src, dest;
        fscanf(file, "%d %d", &src, &dest);
        addEdge(g, src, dest);
    }

    fclose(file);
    return g;
}

// Funcție pentru afișarea listei de adiacență
void printGraph(graph* g) {
    for (int i = 1; i <= g->nr_nodes; i++) {
        printf("Nodul %d: ", i);
        node* temp = g->neighbours[i];
        while (temp) {
            printf("%d ", temp->val);
            temp = temp->next;
        }
        printf("\n");
    }
}

// Funcție pentru eliberarea memoriei
void freeGraph(graph* g) {
    for (int i = 1; i <= g->nr_nodes; i++) {
        node* temp = g->neighbours[i];
        while (temp) {
            node* next = temp->next;
            free(temp);
            temp = next;
        }
    }
    free(g->neighbours);
    free(g);
}

queue* createQueue() {
    queue* q = (queue*)malloc(sizeof(queue));
    q->front = q->rear = -1;
    return q;
}

// Adăugare element în coadă
void enqueue(queue* q, int value) {
    q->rear++;
    q->items[q->rear] = value;
}

// Scoatere element din coadă
int dequeue(queue* q) {
    return q->items[++q->front];
}

// Verificare dacă coada e goală
int isEmpty(queue* q) {
    return q->front == q->rear;
}

// BFS pentru calculul distanțelor față de nodul 1
void bfs(graph* g, int start) {
    queue* q = createQueue();
    int visited[MAX_NODES] = {0};
    int dist[MAX_NODES];

    for (int i = 0; i < MAX_NODES; i++)
        dist[i] = -1;  

    enqueue(q, start);
    visited[start] = 1;
    dist[start] = 0;

    while (!isEmpty(q)) {
        int x = dequeue(q);

        for(node *temp = g->neighbours[x]; temp; temp = temp->next) {
            int y = temp->val;
            if (!visited[y]) {
                visited[y] = 1;
                dist[y] = dist[x] + 1;
                enqueue(q, y);
            }
        }
    }

    // Afișăm distanțele
    printf("Distanțele față de nodul %d:\n", start);
    for (int i = 1; i <= g->nr_nodes; i++)
        printf("Nod %d: %d\n", i, dist[i]);

    free(q);
}

int main() {
    graph* g = readGraph("graf.in");
    if (!g) return 1;

    printGraph(g);
    bfs(g, 1);
    freeGraph(g);

    return 0;
}
