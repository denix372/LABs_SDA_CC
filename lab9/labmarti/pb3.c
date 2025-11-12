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

typedef struct stack {
    int items[MAX_NODES];
    int top;
} stack;

// Creare graf
graph* createGraph(int nr_nodes) {
    graph* g = (graph*)malloc(sizeof(graph));
    g->nr_nodes = nr_nodes;
    g->neighbours = (node**)malloc((nr_nodes + 1) * sizeof(node*));
    
    for (int i = 0; i <= nr_nodes; i++)
        g->neighbours[i] = NULL;
    
    return g;
}

// Adăugare muchie
void addEdge(graph* g, int src, int dest) {
    node* newNode = (node*)malloc(sizeof(node));
    newNode->val = dest;
    newNode->next = g->neighbours[src];
    g->neighbours[src] = newNode;
}

// Citirea grafului din fișier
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

// Creare stivă
stack* createStack() {
    stack* s = (stack*)malloc(sizeof(stack));
    s->top = -1;
    return s;
}

// Push în stivă
void push(stack* s, int value) {
    s->items[++s->top] = value;
}

// Pop din stivă
int pop(stack* s) {
    return s->items[s->top--];
}

void tarjan_ctc(graph *g, int n, int *idx, int *lowlink, int *in_stack, int *indecs, stack *s){
    idx[n] = lowlink[n] = (*indecs)++;
    push(s,n);
    in_stack[n] = 1;

    node *v;
    for(v = g->neighbours[n]; v; v = v->next) {
        if(idx[v->val] == -1){
            tarjan_ctc(g, v->val, idx, lowlink, in_stack, indecs, s);
            if(lowlink[n] > lowlink[v->val])
                lowlink[n] = lowlink[v->val];
        } else if( in_stack[v->val]){
            if(lowlink[n] > idx[v->val])
                lowlink[n] = idx[v->val];
        }
    }

    if(idx[n] == lowlink[n]){
        printf("CTC : ");
        int node;
        do{
            node = pop(s);
            in_stack[node] = 0;
            printf("%d ", node);
        } while(node != n);
        printf("\n");
    }
}

void findSCCs(graph *g){
    stack *s = createStack();
    int idx[MAX_NODES], lowlink[MAX_NODES], in_stack[MAX_NODES];
    int indecs = 0;

    for(int i= 1; i<= g->nr_nodes; i++){
        idx[i] = -1;
        in_stack[i] = 0;
    }

    for(int i=1; i <= g->nr_nodes; i++){
        if(idx[i] == -1)
            tarjan_ctc(g, i, idx, lowlink, in_stack, &indecs, s);
    }
    free(s);
}

void freeGraph(graph *g) {
    for(int i = 1; i <= g->nr_nodes; i++) {
        node *temp = g-> neighbours[i];
        while(temp) {
            node *next = temp->next;
            free(temp);
            temp = next;
        }
    }
    free(g->neighbours);
    free(g);
}

void tarjan_bc(graph *g, int n, int parent, int *idx, int *lowlink, int *indecs, stack *s){
    idx[n] = lowlink[n] = (*indecs)++;
    node *v;
    for(v = g->neighbours[n]; v; v = v->next){
        if(v->val == parent) 
            continue;
        
        if(idx[v->val] == -1) {
            // Muchie de arbore: stocăm (n, v->val)
            push(s, n);
            push(s, v->val);
            tarjan_bc(g, v->val, n, idx, lowlink, indecs, s);
            
            // Actualizează lowlink-ul lui n
            if(lowlink[n] > lowlink[v->val])
                lowlink[n] = lowlink[v->val];
            
            // Dacă lowlink[v] >= idx[n], atunci (n,v) delimitează o componentă biconexă
            if(lowlink[v->val] >= idx[n]){
                printf("componenta biconexa: ");
                int x, y;
                do {
                    y = pop(s); // va returna v, apoi alte valori
                    x = pop(s); // va returna n corespunzător
                    printf("(%d -> %d) ", x, y);
                } while(!(x == n && y == v->val));
                printf("\n");
            }
        }
        else if(idx[v->val] < idx[n]) { 
            // Muchie de tip back edge
            if(lowlink[n] > idx[v->val])
                lowlink[n] = idx[v->val];
            // Stocăm și muchia de tip back edge
            push(s, n);
            push(s, v->val);
        }
    }
}

void findBiconnectedComponents(graph *g) {
    stack *s = createStack();
    int idx[MAX_NODES], lowlink[MAX_NODES];
    int indecs = 0;

    for(int i = 1; i <= g->nr_nodes; i++){
        idx[i] = -1;
        // (optional) lowlink[i] = -1;
    }

    for(int i = 1; i <= g->nr_nodes; i++){
        if(idx[i] == -1)
            tarjan_bc(g, i, -1, idx, lowlink, &indecs, s);
    }
    
    if(s->top != -1){
        printf("Componenta biconexa (reziduală): ");
        while(s->top != -1){
            int v = pop(s);
            int u = pop(s);
            printf("(%d -> %d) ", u, v);
        }
        printf("\n");
    }
    free(s);
}


int main(){
    graph* g = readGraph("graf.in");
    if(!g)
        return 1;
    findSCCs(g);
    findBiconnectedComponents(g);
    freeGraph(g);
    return 0;
}
