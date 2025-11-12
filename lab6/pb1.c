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

int search(TTree t, Item a) {
    if (t == NULL)
        return 0;

    if (t->elem == a)
        return 1;
    else if (a < t->elem)
        return search(t->lt, a);
    else
        return search(t->rt, a);
}

int main() {
    TTree root = initTree();
    int n,x,i;
    scanf("%d",&n);
    for(int i=0;i<n;i++){
        scanf("%d",&x);
        root = insert(root, x);
    }
    
    scanf("%d",&x);
    if(search(root,x))
        printf("Elementul este in arbore\n");
    else printf("Elementul nu este in arbore\n");

    return 0;
}
