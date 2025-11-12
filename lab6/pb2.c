#include <stdio.h>
#include <stdlib.h>

typedef int Item;
typedef struct node {
    Item elem;
    struct node *lt, *rt;
} TreeNode, *TTree;

typedef struct queue {
    TreeNode *data;
    struct queue *next;
} Queue;

TTree initTree() {
    return NULL;
}

TTree buildNode(Item a, TTree ltree, TTree rtree) {
    TTree t = (TTree)malloc(sizeof(TreeNode));
    t->elem = a;
    t->lt = ltree;
    t->rt = rtree;
    return t;
}

TTree insert(TTree t, Item a) {
    if (t == NULL)
        return buildNode(a, NULL, NULL);

    if (a < t->elem)
        t->lt = insert(t->lt, a);
    else if (a > t->elem)
        t->rt = insert(t->rt, a);
    return t;
}

void initQueue(Queue **q) {
    *q = NULL;
}

void enqueue(Queue **q, TreeNode *node) {
    Queue *temp = (Queue *)malloc(sizeof(Queue));
    temp->data = node;
    temp->next = NULL;

    if (*q == NULL) {
        *q = temp;
    } else {
        Queue *rear = *q;
        while (rear->next != NULL)
            rear = rear->next;
        rear->next = temp;
    }
}

TreeNode *dequeue(Queue **q) {
    if (*q == NULL)
        return NULL;

    TreeNode *node = (*q)->data;
    Queue *temp = *q;
    *q = (*q)->next;
    free(temp);
    return node;
}

int isEmpty(Queue *q) {
    return q == NULL;
}

//parcurgere in latime 
void bfs(TTree root) {
    if (!root) return;
    Queue *q;
    initQueue(&q);
    enqueue(&q, root);
    printf("Parcurgere în lățime: ");
    while (!isEmpty(q)) {
        TreeNode *node = dequeue(&q);
        printf("%d ", node->elem);
        if (node->lt) enqueue(&q, node->lt);
        if (node->rt) enqueue(&q, node->rt);
    }
    printf("\n");
}

int main() {
    TTree root = initTree();
    int x;

    while (scanf("%d", &x) > 0)
        root = insert(root, x);
    bfs(root);

    return 0;
}
