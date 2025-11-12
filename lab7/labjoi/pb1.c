#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode{
    int key;
    struct TreeNode *lt,*rt, *father;
}TreeNode;

TreeNode *buildTree(int key, TreeNode *ltree, TreeNode *rtree,
                    TreeNode *father){
    TreeNode *t = malloc(sizeof(TreeNode));
    t->key = key;
    t->lt = ltree;
    t->rt = rtree;
    t->father = father;
    return t;
}

TreeNode *insert(TreeNode *t, int key, TreeNode *father){
    if(t==NULL)
        return buildTree(key, NULL, NULL, father);
    if(key<t->key)
        t->lt = insert(t->lt, key, t);
    else t->rt = insert(t->rt, key, t);
    return t;
}

//1)
TreeNode *buildDSTFfromArray(int v[], int size){
    TreeNode *root = NULL;
    for(int i=0;i<size;i++){
        root = insert(root, v[i], NULL);
    }
    return root;
}

TreeNode *search(TreeNode *t, int key){
    if(t==NULL) return t;
    if(t->key == key ) 
        return t;
    if(key < t->key)
        return search(t->lt, key);
    return search(t->rt,key);
}

TreeNode *findMin(TreeNode *t){
    if(t==NULL) 
        return NULL;
    if(t->lt == NULL)
        return t;
    return findMin(t->rt);
}

TreeNode *findMax(TreeNode *t){
    while(t!=NULL && t->rt !=NULL)
        t = t->rt;
    return t;
}

TreeNode *search_prev(TreeNode *t, int key){
    TreeNode *node = search(t,key);
    if(node == NULL)
        return NULL;
    if(node->lt != NULL)
        return findMax(node->lt);

    TreeNode *pred = node->father;
    while(pred != NULL && node == pred->lt){
        node = pred;
        pred = pred->father;
    }
    return pred;
}


TreeNode *search_next(TreeNode *t, int key){
    TreeNode *node = search(t,key);
    if(node == NULL)
        return NULL;

    if(node->rt != NULL)
        return findMin(node->rt);

    TreeNode *succ = node->father;
    while(succ != NULL && node == succ->rt){
        node = succ;
        succ = succ->father;
    }
    return succ;
}

void freeTree(TreeNode *t){
    if(t==NULL)
        return;
    freeTree(t->lt);
    freeTree(t->rt);
    free(t);
}

void visit(TreeNode *t){
    printf("%d ", t->key);
}

//2)
void preOrder(TreeNode* t){
    //RSD
    if(t==NULL)
        return;
    visit(t);
    preOrder(t->lt);
    preOrder(t->rt);
}

void inOrder(TreeNode *t){
    //SRD
    if(t==NULL)
        return;
    inOrder(t->lt);
    visit(t);
    inOrder(t->rt);
}

void postOrder(TreeNode* t){
    //SDR
    if(t==NULL)
        return;
    postOrder(t->lt);
    postOrder(t->rt);
    visit(t);
}

//4)
int printLeavesDRS(TreeNode *t) {
    if (t == NULL)
        return 0;
    int count = 0;

    // Parcurgere în ordinea DRS
    count += printLeavesDRS(t->rt);

    if (t->lt == NULL && t->rt == NULL) {
        visit(t);
        count++;
    }
    count += printLeavesDRS(t->lt);
    return count;
}

//5
TreeNode *findLCA(TreeNode *t, int val1, int val2){
    if(t == NULL)
        return t;
    if(val1 < t->key && val2 < t->key)
        return findLCA(t->lt, val1, val2);
    else if(val1 > t->key && val2 > t->key)
        return findLCA(t->rt, val1, val2);
    else return t; 
}

// Funcție auxiliară pentru numărarea nodurilor pare la niveluri > n
void countEvenNodes(TreeNode *t, int level, int n, int *evenCount, int *totalCount) {
    if (t == NULL)
        return;
    
    (*totalCount)++; // Incrementăm numărul total de noduri
    if (level > n && t->key % 2 == 0)
        (*evenCount)++; // Incrementăm nodurile pare doar dacă sunt la nivel > n

    countEvenNodes(t->lt, level + 1, n, evenCount, totalCount);
    countEvenNodes(t->rt, level + 1, n, evenCount, totalCount);
}

// Funcția procent: returnează procentul nodurilor pare aflate pe niveluri > n
float procent(TreeNode *radacina, int n) {
    if (radacina == NULL)
        return 0.0;

    int evenCount = 0, totalCount = 0;
    countEvenNodes(radacina, 0, n, &evenCount, &totalCount);

    if (totalCount == 0)
        return 0.0;

    return (float)evenCount / totalCount * 100;
}

// Testare
int main() {
    int v[] = {10, 5, 15, 3, 7, 13, 17, 2, 6, 12, 18};
    int size = sizeof(v) / sizeof(v[0]);
    TreeNode *root = NULL;

    // Construim arborele binar de căutare din vectorul v[]
    for (int i = 0; i < size; i++)
        root = insert(root, v[i], NULL);

    int nivel_n = 1;
    printf("Procentul de noduri pare aflate la niveluri > %d este: %.2f%%\n", nivel_n, procent(root, nivel_n));

    freeTree(root);
    return 0;
}
