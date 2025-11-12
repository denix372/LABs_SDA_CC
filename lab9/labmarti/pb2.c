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

typedef struct stack{
    int items[MAX_NODES];
    int top;
}stack;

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


stack *createStack(){
    stack *s = malloc(sizeof(stack));
    s->top = -1;
    return s;
}

void push(stack* s, int val){
    s->items[++s->top] = val;
}

int pop(stack *s){
    return s->items[s->top--];
}

void dfs(graph *g, int nod, int visited[], int discover_time[], int finish_time[], stack *s, int *time){
    visited[nod] = 1;
    discover_time[nod] = (*time)++;
    
    node *y;
    for(y = g->neighbours[nod]; y; y = y -> next)
        if(visited[y->val]==0)
            dfs(g, y->val, visited, discover_time, finish_time, s, time);
    
    finish_time[nod] = (*time)++;
    printf("Nod %d - Discover Time: %d, Finish Time: %d\n", nod, discover_time[nod], finish_time[nod]);
    push(s, nod);
}

void apel_dfs(graph *g, stack * s){
    int visited[MAX_NODES] = {0};
    int discover_time[MAX_NODES] = {0};
    int finish_time[MAX_NODES] = {0};

    int i, time = 0;
    for(i= 1; i <= g->nr_nodes; i++)
        if(visited[i]==0)
            dfs(g, i, visited, discover_time, finish_time, s, &time);

}

graph *transposeGraph(graph *g){
    graph *gt = createGraph(g->nr_nodes);
    int i;
    for(i = 1; i <= g->nr_nodes; i++){
        node *temp;
        for(temp = g->neighbours[i]; temp; temp = temp ->next )
            addEdge(gt, temp->val, i);
    }
    return gt;
}

void dfsTranspose(graph *gt, int nod, int visited[]){
    visited[nod] = 1; 
    printf("%d ", nod); //afisam componenta tare conexa

    node *y;
    for(y = gt->neighbours[nod]; y; y = y -> next)
        if(visited[y->val]==0)
            dfsTranspose(gt, y->val, visited);
    
}

//implementare algoritm Kosaraju 
void SCC(graph *g) {
    stack *s = createStack();
    apel_dfs(g,s);

    graph *gt = transposeGraph(g);
    int visited[MAX_NODES] = {0};

    printf("Componentele tare conexe:\n");
    while(s->top != -1){
        int node = pop(s);
        if(!visited[node]){
            dfsTranspose(gt, node, visited);
            printf("\n");
        }
    }
    free(s);
    free(gt);
}


int main() {
    graph* g = readGraph("graf.in");
    if (!g) return 1;

    printGraph(g);
    SCC(g);

    freeGraph(g);
    return 0;
}
