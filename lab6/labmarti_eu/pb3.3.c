#include <stdio.h>
#include <stdlib.h>

typedef struct Tree{
    int elem;
    struct Tree *lt, *rt;
}Tree;

Tree *buildNod(int a, Tree *ltree, Tree *rtree){
    Tree *t = malloc(sizeof(Tree));
    t->elem = a;
    t->lt = ltree;
    t->rt = rtree;
    return t;
}

Tree *insertNod(Tree *t, int cheie){
    if(t==NULL)
        return buildNod(cheie, NULL, NULL);
    if(cheie < t->elem)
        t->lt = insertNod(t->lt, cheie);
    else 
        t->rt = insertNod(t->rt, cheie);   
    return t;
}

void visit(Tree *t){
    printf("%d ", t->elem);
}

void PostOrder(Tree *t){
    //SDR 
    if(t==NULL) return;
    PostOrder(t->lt);
    PostOrder(t->rt);
    visit(t);
}

int main(){
    Tree *root = NULL;
    int val;
    while(scanf("%d",&val)>0)
        root = insertNod(root, val);
    PostOrder(root);
    printf("\n");
    return 0;
}