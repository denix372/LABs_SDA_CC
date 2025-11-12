 #include <stdio.h>
 #include <stdlib.h>
 
 typedef struct BSTree {
    int key;
    struct BSTree *lt, *rt;
 } BSTree;

 BSTree *buildNod(int a, BSTree *ltree, BSTree* rtree){
    BSTree *t = malloc(sizeof(BSTree));
    t->key = a;
    t->lt = ltree;
    t->rt = rtree;
    return t;
 }

BSTree *insert(BSTree *t, int key){
    if(t==NULL) 
        return buildNod(key, NULL, NULL); 
    if(key < t->key) 
        t->lt = insert(t->lt, key);
    else t->rt = insert(t->rt, key);
    return t;
}

BSTree *search(BSTree *t, int key){
    if(t==NULL) return NULL;
    if(t->key == key) return t;
    if(key < t->key)
        return search(t->lt, key);
    return search(t->rt, key);
}

BSTree *findMin(BSTree *t){
    while(t!=NULL && t->lt!=NULL)
        t = t->lt;
    return t;
}

BSTree *delete(BSTree *t, int key){
    if(t==NULL)
        return t;

    if(key < t->key)
        t->lt = delete(t->lt, key);
    else if(key > t->key)
        t->rt = delete(t->rt, key);
    else{
        if(t->lt == NULL){
            BSTree *temp = t->rt;
            free(t);
            return temp;
        }
        else if(t->rt == NULL){
            BSTree *temp = t->rt;
            free(t);
            return temp;
        }
        BSTree* temp = findMin(t->rt);
        t->key = temp ->key;
        t->rt = delete(t->rt, temp->key);
    }
    return t;
}

void visit(BSTree* t){
    printf("%d ", t->key);
}


void preOrder(BSTree* t){
    //RSD
    if(t==NULL)
        return;
    visit(t);
    preOrder(t->lt);
    preOrder(t->rt);
}

void inOrder(BSTree* t){
    //SRD
    if(t==NULL)
        return;
    inOrder(t->lt);
    visit(t);
    inOrder(t->rt);
}

void postOrder(BSTree* t){
    //SDR
    if(t==NULL)
        return;
    postOrder(t->lt);
    postOrder(t->rt);
    visit(t);
}


int height(BSTree *t) {
    if (t == NULL)
        return -1;
    int hLeft = height(t->lt);
    int hRight = height(t->rt);
    if(hLeft > hRight)
        return hLeft +1;
    return hRight + 1;
}

void freeTree(BSTree *t) {
    if (t == NULL)
        return;
    freeTree(t->lt);
    freeTree(t->rt);
    free(t);
}

int main(){
    BSTree *root = NULL;
    int val;
    while(scanf("%d",&val)>0)
        root = insert(root, val);

    printf("Parcurgere (in)ordine:\n");
    inOrder(root);
    printf("\nArborerele dupa stergerea elementului 2:\n");
    delete(root, 2);
    inOrder(root);
    printf("\nInaltimea arborelui este: %d\n", height(root));
    freeTree(root);
    return 0;
}