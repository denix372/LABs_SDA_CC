#include <stdio.h>
#include <stdlib.h>

typedef int Item;
typedef struct node {
    Item elem;
    struct node *lt, *rt;
} TreeNode, *TTree;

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

void inorder(TTree root) {
    if (root) {
        inorder(root->lt);
        printf("%d ", root->elem);
        inorder(root->rt);
    }
}

int main() {
    TTree root = initTree();
    int x;
    while (scanf("%d", &x) > 0)
        root = insert(root, x);

    printf("Parcurgere în inordine: ");
    inorder(root);
    printf("\n");

    return 0;
}
