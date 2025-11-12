#include <stdio.h>
#include <stdlib.h>

typedef struct node {
    int val;
    struct node *left, *right;
} Node;

typedef struct Heap {
    int no_nodes;
    Node *root;
} Heap;

Node *createNode(int val) {
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->val = val;
    newNode->left = newNode->right = NULL;
    return newNode;
}

void swap(Node *a, Node *b) {
    int temp = a->val;
    a->val = b->val;
    b->val = temp;
}

// Determină poziția de inserare în arbore, folosind reprezentarea binară a numărului de noduri
Node *findInsertPosition(Heap *h) {
    if (h->no_nodes == 0) return NULL;

    int path = h->no_nodes + 1;
    Node *parent = h->root;
    int bitmask = 1 << (31 - __builtin_clz(path)); // Elimină primul bit
    while (bitmask > 1) {
        if (path & bitmask) {
            if (!parent->right) return parent;
            parent = parent->right;
        } else {
            if (!parent->left) return parent;
            parent = parent->left;
        }
        bitmask >>= 1;
    }
    return parent;
}

// Inserare nod în Heap
void insert(Heap *h, int val) {
    Node *newNode = createNode(val);
    h->no_nodes++;

    if (!h->root) {
        h->root = newNode;
        return;
    }

    Node *parent = findInsertPosition(h);
    if (!parent->left)
        parent->left = newNode;
    else
        parent->right = newNode;

    // Filtrare în sus pentru menținerea Heap-Max
    while (parent && parent->val < newNode->val) {
        swap(parent, newNode);
        newNode = parent;
        parent = findInsertPosition(h);
    }
}

// Determină poziția ultimului nod inserat
Node *findLastNode(Heap *h) {
    int path = h->no_nodes;
    Node *node = h->root;
    int bitmask = 1 << (31 - __builtin_clz(path));
    while (bitmask > 1) {
        if (path & bitmask)
            node = node->right;
        else
            node = node->left;
        bitmask >>= 1;
    }
    return node;
}

// Ștergere radacina și refacerea Heapului
void remove_root(Heap *h) {
    if (!h->root) return;

    Node *lastNode = findLastNode(h);
    if (!lastNode) return;

    swap(h->root, lastNode);
    free(lastNode);
    h->no_nodes--;

    // Filtrare în jos pentru restaurarea Heap-Max
    Node *parent = h->root;
    while (parent) {
        Node *maxChild = NULL;
        if (parent->left && (!parent->right || parent->left->val > parent->right->val))
            maxChild = parent->left;
        else if (parent->right)
            maxChild = parent->right;

        if (maxChild && maxChild->val > parent->val) {
            swap(parent, maxChild);
            parent = maxChild;
        } else {
            break;
        }
    }
}

// Afișare heap în preordine
void printHeap(Node *node) {
    if (!node) return;
    printf("%d ", node->val);
    printHeap(node->left);
    printHeap(node->right);
}

// Testare funcții
int main() {
    Heap h = {0, NULL};

    insert(&h, 50);
    insert(&h, 30);
    insert(&h, 40);
    insert(&h, 10);
    insert(&h, 5);
    insert(&h, 20);

    printf("Heap inițial (Preorder):\n");
    printHeap(h.root);
    printf("\n");

    while (h.no_nodes > 0) {
        printf("Eliminare rădăcină: %d\n", h.root->val);
        remove_root(&h);
        printHeap(h.root);
        printf("\n");
    }

    return 0;
}
