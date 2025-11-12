 #include <stdio.h>
 #include <stdlib.h>
 
 typedef struct BSTree {
    int key;
    struct BSTree *lt, *rt, *father;
 } BSTree;

 BSTree *buildNod(int a, BSTree *ltree, BSTree* rtree, BSTree *father){
    BSTree *t = malloc(sizeof(BSTree));
    t->key = a;
    t->lt = ltree;
    t->rt = rtree;
    t->father = father;
    return t;
 }

BSTree *insert(BSTree *t, int key, BSTree *father){
    if(t==NULL) 
        return buildNod(key, NULL, NULL, father); 
    if(key < t->key) 
        t->lt = insert(t->lt, key, t);
    else t->rt = insert(t->rt, key, t);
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

BSTree *findMax(BSTree *t){
    while(t!=NULL && t->rt!=NULL)
        t = t->rt;
    return t;
}

BSTree *search_prev(BSTree *t, int key){
    BSTree *node = search(t,key);
    if(node == NULL)
        return NULL;
    if(node->lt != NULL)
        return findMax(node->lt);

    BSTree *pred =  node->father;
    while(pred!= NULL && node == pred->lt){
        node = pred;
        pred = pred->father;
    }
    return pred;
}

BSTree *search_next(BSTree *t, int key){
    BSTree *node = search(t,key);
    if(node == NULL)    
        return NULL;

    if(node->rt!=NULL)
        return findMin(node->rt);

    BSTree *succ = node->father;
    while(succ !=NULL && node == succ->rt){
        node = succ;
        succ = succ->father;
    }
    return succ;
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
            if(temp)
                temp->father = t->father;
            free(t);
            return temp;
        }
        else if(t->rt == NULL){
            BSTree *temp = t->rt;
            if(temp)
                temp->father = t->father;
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
        root = insert(root, val, NULL);

    printf("Cea mai mare val mai mica decat 7 este %d\n",
        search_prev(root, 7)->key);
    printf("Cea mai mica val mai mare decat 2 este %d\n",
        search_next(root, 2)->key);
    
    return 0;
}