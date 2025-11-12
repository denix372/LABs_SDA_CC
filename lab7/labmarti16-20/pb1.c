#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Treap_node {
    int key, priority;
    struct Treap_node *left, *right, *parent;
    int nr_nodes;
}Treap_node;

Treap_node *buildNod(int key) {
    Treap_node *t = malloc(sizeof(Treap_node));
    t->key = key;
    t->priority = rand();
    t->left = t->right = t->parent = NULL;
    t->nr_nodes = 1;
    return t;
}

void updateNodes(Treap_node *t) {
    if (t) {
        t->nr_nodes = 1;
        if (t->left)
            t->nr_nodes += t->left->nr_nodes;
        if (t->right)
            t->nr_nodes += t->right->nr_nodes;
    }
}

Treap_node *rotatieLaDreapta(Treap_node *y) {
    Treap_node *x = y->left;
    y->left = x->right;
    if (x->right) x->right->parent = y;
    x->right = y;
    x->parent = y->parent;
    y->parent = x;
    
    updateNodes(y);
    updateNodes(x);
    return x;
}

Treap_node *rotatieLaStanga(Treap_node *x) {
    Treap_node *y = x->right;
    x->right = y->left;
    if (y->left) y->left->parent = x;
    y->left = x;
    y->parent = x->parent;
    x->parent = y;
    
    updateNodes(x);
    updateNodes(y);
    return y;
}

Treap_node *insert(Treap_node *t, int key) {
    if (t == NULL)
        return buildNod(key);

    if (key < t->key) {
        t->left = insert(t->left, key);
        t->left->parent = t;
        if (t->left->priority > t->priority)
            t = rotatieLaDreapta(t);
    } else {
        t->right = insert(t->right, key);
        t->right->parent = t;
        if (t->right->priority > t->priority)
            t = rotatieLaStanga(t);
    }

    updateNodes(t);
    return t;
}
Treap_node *delete(Treap_node *t, int key) {
    if (t == NULL)
        return NULL;

    if (key < t->key)
        t->left = delete(t->left, key);
    else if (key > t->key)
        t->right = delete(t->right, key);
    else {
        if (t->left == NULL) {
            Treap_node *temp = t->right;
            free(t);
            return temp;
        } else if (t->right == NULL) {
            Treap_node *temp = t->left;
            free(t);
            return temp;
        }

        // Mutăm nodul prin rotații până devine frunză
        if (t->left->priority > t->right->priority)
            t = rotatieLaDreapta(t);
        else
            t = rotatieLaStanga(t);

        t = delete(t, key);
    }

    updateNodes(t);
    return t;
}

int findKth(Treap_node *t, int k) {
    if (t == NULL) return -1;

    int leftSize = (t->left) ? t->left->nr_nodes : 0;

    if (k == leftSize + 1)
        return t->key;
    else if (k <= leftSize)
        return findKth(t->left, k);
    else
        return findKth(t->right, k - leftSize - 1);
}


void split(Treap_node *t, int key, Treap_node **left, Treap_node **right) {
    if (!t) {
        *left = *right = NULL;
        return;
    }

    if (key < t->key) {
        split(t->left, key, left, &(t->left));
        *right = t;
    } else {
        split(t->right, key, &(t->right), right);
        *left = t;
    }

    updateNodes(t);
}

Treap_node *join(Treap_node *left, Treap_node *right) {
    if (!left)
        return right;
    if (!right)
        return left;

    if (left->priority > right->priority) {
        left->right = join(left->right, right);
        updateNodes(left);
        return left;
    } else {
        right->left = join(left, right->left);
        updateNodes(right);
        return right;
    }
}

void inOrder(Treap_node *t) {
    if (!t) return;
    inOrder(t->left);
    printf("(%d, %d) ", t->key, t->priority);
    inOrder(t->right);
}

void freeTreap(Treap_node *t) {
    if (!t) return;
    freeTreap(t->left);
    freeTreap(t->right);
    free(t);
}

int main() {
    srand(time(NULL)); 

    Treap_node *root = NULL;
    root = insert(root, 50);
    root = insert(root, 30);
    root = insert(root, 70);
    root = insert(root, 40);
    root = insert(root, 60);

    printf("Parcurgere (in)ordine:\n");
    inOrder(root);
    printf("\nAl 3-lea element este: %d\n", findKth(root, 3));

    Treap_node *left, *right;
    split(root, 40, &left, &right);
    printf("Arborele stâng după split:\n");
    inOrder(left);
    printf("\nArborele drept după split:\n");
    inOrder(right);

    root = join(left, right);
    printf("\nArborele după join:\n");
    inOrder(root);
    printf("\n");
    
    freeTreap(root);
    return 0;
}