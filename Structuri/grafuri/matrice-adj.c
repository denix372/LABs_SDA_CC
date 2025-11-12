#include <stdio.h>
#include <stdlib.h>
#define M 100

typedef struct {
    int n,m;
    int **a;
}Graf;

typedef struct StackNode {
    int data;
    struct StackNode *next;
} StackNode, *Stack;

typedef struct QueueNode {
    int data;
    struct QueueNode *next;
} QueueNode, *Queue;

Graf initGraph(Graf g, int n) {
    int i;
    g.n = n;
    g.m = 0;
    g.a = malloc((n + 1) * sizeof(int *));
    for(i = 1; i <= n; i++)
        g.a[i] = calloc(n + 1, sizeof(int ));
    return g;
}

Graf insertEdge(Graf g, int x, int y) {
    g.a[x][y] = 1;
    g.m++;
    return g;
}

int getEdge(Graf g, int x, int y) {
    return g.a[x][y];
}

Graf removeEdge(Graf g, int x, int y) {
    g.a[x][y] = 0;
    g.m--;
    return g;
}

Graf removeVertex(Graf g, int x) {
    int i;
    for(i = 1 ; i <= g.n; i++) {
        removeEdge(g,x,i);
        removeEdge(g,i,x);
    }
    return g;
}

//matrice + lista
void dfs(Graf g, int v, int vazut[] ) {
    int w, n = g.n;
    vazut[v] = 1;
    printf("%d ", v);
    for(w = 1; w <= n ; w ++)
        if(getEdge(g,v,w) && vazut[w] == 0)
            dfs(g, w,vazut);
}

//-------------------- dfs iterativ

Stack initStack() {
    return NULL;
}

int isEmptyStack(Stack s) {
    return s == NULL;
}

Stack push(Stack s, int el) {
    StackNode *newNode = malloc(sizeof(StackNode));
    newNode->data = el;
    newNode->next = s;
    return newNode;
}

int pop(Stack *s) {
    if (*s == NULL) {
        printf("Stiva vida\n");
        return -1; 
    }
    int element = (*s)->data;
    StackNode *temp = *s;
    *s = (*s)->next;
    free(temp);
    return element;
}

//matrice + lista
void dfs_iterativ(Graf g, int v, int vazut[]) {
    int x, y;
    Stack s = initStack();
    s = push(s, v); 
    while (!isEmptyStack(s)) {
        x = pop(&s);
        vazut[x] = 1;
        printf("%d ", x);
        for (y = g.n; y >= 1; y--)
            if (getEdge(g, x, y) && !vazut[y]) {
                vazut[y] = 1;
                s = push(s, y);
            }
    }
}

//--------------------------

//matrice + lista
void df(Graf g) {
    int vazut[M] = {0};
    int v;
    for(v = 1; v <= g.n ; v++)
        if(!vazut[v]) {
            printf("Explorare din nodul %d \n", v);
            dfs(g,v,vazut);
        }
    printf("\n");
}

//-------------------------

Queue initQueue() {
    return NULL;
}

int isEmptyQueue(Queue q) {
    return q == NULL;
}

Queue enqueue(Queue q, int el) {
    QueueNode *newNode = (QueueNode *)malloc(sizeof(QueueNode));
    if (!newNode) {
        printf("Memorie insuficientă\n");
        return q;
    }
    newNode->data = el;
    newNode->next = NULL;
    
    if (q == NULL) {
        return newNode;
    } else {
        QueueNode *temp = q;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
    return q;
}

int dequeue(Queue *q) {
    if (isEmptyQueue(*q)) {
        printf("Coada este goală\n");
        return -1;  // sau altă valoare de eroare
    }
    int el = (*q)->data;
    QueueNode *temp = *q;
    *q = (*q)->next;
    free(temp);
    return el;
}

//matrice + lista
void bfs(Graf g, int v, int vazut[]) {
    int x, y;
    Queue q = initQueue();
    vazut[v] = 1;
    q = enqueue(q, v);
    while(!isEmptyQueue(q)) {
        x = dequeue(&q);
        for(y = 1; y <= g.n; y++)
            if(getEdge(g, x, y) && vazut[y] == 0) {
                printf("%d - %d\n", x, y);
                vazut[y] = 1;
                q = enqueue(q, y);
            }
    }
}

void dist_min(Graf g, int v, int vazut[], int d[], int p[]) {
    int x, y;
    Queue q = initQueue();
    vazut[v] = 1;
    d[v] = 0;
    p[v] = 0;
    q = enqueue(q,v);
    while(!isEmptyQueue(q)) {
        x = dequeue(&q);
        for(y = 1; y <= g.n; y++)
            if(getEdge(g,x,y) && vazut[y] == 0) {
                vazut[y] = 1;
                d[y] = d[x] + 1;
                p[y] = x;
                q = enqueue(q,y);
            }
    }
}



int isTree(Graf g) {
    if(g.m != g.n - 1)
        return 0;
    int visited[M] = {0};
    dfs(g, 1, visited);

    for(int i = 1; i <= g.n; i++)
        if(!visited[i])
            return 0;
    return 1;
}

int isConex(Graf g) {
    int i, visited[M] = {0}; 
    dfs(g, 1, visited);
    
    for (i = 1; i <= g.n; i++)
        if (!visited[i])
            return 0; 
    return 1; 
}

//doar pentru matrice
Graf getTranspose(Graf g) {
    Graf gt = initGraph(gt, g.n);
    int i, j;
    for(i = 1; i <= g.n; i++) 
        for(j = 1; j <= g.n; j++) 
            if(g.a[i][j]) 
                gt.a[j][i] = 1;
    return gt;
}

//kosaraju
int isStronglyConnected(Graf g) {
    int *visited = calloc(g.n + 1, sizeof(int));

    dfs(g, 1, visited);
    for(int i = 1; i <= g.n; i++) 
        if(!visited[i]) {
            free(visited);
            return 0;
        }
    free(visited);

    Graf gt = getTranspose(g);
    visited = calloc(g.n + 1, sizeof(int));
    dfs(gt, 1, visited);
    for(int i = 1; i <= g.n; i++)
        if(!visited[i]) {
            free(visited);
            return 0;
        }
    free(visited);
    return 1;
}

int isBipartite(Graf g) {
    int color[M],  i, u, v;
    // Inițial, toate nodurile sunt necolorate (-1)
    for(i = 1; i <= g.n; i++)
        color[i] = -1;
    
    for(int start = 1; start <= g.n; start++) {
        if(color[start] == -1) {
            Queue q = initQueue();
            color[start] = 0;
            q = enqueue(q, start);
            
            while(!isEmptyQueue(q)) {
                u = dequeue(&q);
                for(v = 1; v <= g.n; v++) {
                    if(getEdge(g, u, v)) {
                        if(color[v] == -1) {
                            color[v] = 1 - color[u];
                            q = enqueue(q, v);
                        }
                        else if(color[v] == color[u]) {
                            return 0;
                        }
                    }
                }
            }
        }
    }
    return 1;
}

//----------- verificare Hamiltonian
// Verifică dacă se poate adăuga nodul v la calea curentă la poziția pos
int isSafe(int v, Graf g, int *path, int pos) {
    if (!getEdge(g, path[pos - 1], v))
        return 0;
    
    for (int i = 0; i < pos; i++)
        if (path[i] == v)
            return 0;
    return 1;
}

// Funcție recursivă de backtracking pentru a construi un ciclu Hamiltonian (matrice)
int hamCycleUtil(Graf g, int *path, int pos) {
    if (pos == g.n) {
        if (getEdge(g, path[pos - 1], path[0]))
            return 1;
        return 0;
    }
    
    for (int v = 2; v <= g.n; v++) {
        if (isSafe(v, g, path, pos)) {
            path[pos] = v;
            if (hamCycleUtil(g, path, pos + 1))
                return 1;
            path[pos] = -1;
        }
    }
    return 0;
}

int isHamiltonian(Graf g) {
    int *path = malloc(g.n * sizeof(int));
    for (int i = 0; i < g.n; i++)
        path[i] = -1;
    path[0] = 1;
    
    int res = hamCycleUtil(g, path, 1);
    free(path);
    return res;
}

//------------

int isEulerian(Graf g) {
    if (!isConnected(g))
        return 0;
    
    // Condiția 2: Fiecare vârf să aibă grad par
    for (int i = 1; i <= g.n; i++) {
        int degree = 0;
        for (int j = 1; j <= g.n; j++) {
            degree += g.a[i][j];
        }
        if (degree % 2 != 0)
            return 0;
    }
    
    return 1;
}

int main() {
    int i, j;
    Graf g;
    
    // Inițializare graf cu 5 noduri
    g = initGraph(g, 5);

    // Adăugare arce
    g = insertEdge(g, 1, 2);
    g = insertEdge(g, 1, 3);
    g = insertEdge(g, 2, 4);
    g = insertEdge(g, 3, 5);

    df(g);

    // Verificare existență arc
    printf("Exista arcul (1,2)?\n%s\n", getEdge(g, 1, 2) ? "Da" : "Nu");
    printf("Exista arcul (3,4)?\n%s\n", getEdge(g, 3, 4) ? "Da" : "Nu");

    if(isTree(g))
        printf("\nGraful este un arbore\n");
    else printf("\nGraful nu este un arbore\n");

        
    if(isConex(g))
        printf("\nGraful este conex\n");
    else printf("\nGraful nu este conex\n");

    if(isStronglyConnected(g))
        printf("\nGraful este tare conex\n");
    else printf("\nGraful nu este tare conex\n");

     if(isBipartite(g))
        printf("\nGraful este biparid\n");
    else printf("\nGraful nu este bipartid\n");

     if (isHamiltonian(g))
        printf("Graful este Hamiltonian (are ciclu Hamiltonian).\n");
    else
        printf("Graful NU este Hamiltonian.\n");

    // Eliminare arc
    g = removeEdge(g, 1, 2);
    printf("Dupa eliminare, exista arcul (1,2)?\n%s\n", getEdge(g, 1, 2) ? "Da" : "Nu");

    // Eliminare nod
    g = removeVertex(g, 3);
    printf("S-a eliminat nodul 3\n");

    // Afișare matrice de adiacență
    printf("Matricea de adiacență:\n");
    for (i = 1; i <= g.n; i++) {
        for (j = 1; j <= g.n; j++) {
            printf("%d ", g.a[i][j]);
        }
        printf("\n");
    }

    int vazut[M] = {0};  // Inițializare vector vizitare
    printf("Apelare bfs:\n");
    bfs(g, 1, vazut); 

    int d[M] = {0};  // Vector de distanțe
    int p[M] = {0};  // Vector de predecesori

    printf("Apelare dist_min:\n");
    // Resetăm vectorul `vazut`
    for (int i = 1; i <= g.n; i++) {
        vazut[i] = 0;
        d[i] = M;  // Inițializăm distanțele la "infinit"
        p[i] = -1; // Inițializăm predecesorii cu -1 (nod inexistent)
    }

    printf("Apelare dist_min:\n");
    dist_min(g, 1, vazut, d, p);

    // Afișare rezultate
    printf("Distanțele minime de la nodul 1:\n");
    for (int i = 1; i <= g.n; i++) 
        printf("Nodul %d: dist = %d, pred = %d\n", i, d[i], p[i]);
    

    // Eliberare memorie
    for (i = 1; i <= g.n; i++) {
        free(g.a[i]);
    }
    free(g.a);

    return 0;
}
