#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode{
    int elem;
    struct TreeNode *lt, *rt;
}TreeNode;

TreeNode* buildNod(int a, TreeNode* ltree, TreeNode* rtree){
    TreeNode* t = malloc(sizeof(TreeNode));
    t->elem = a;
    t->lt = ltree;
    t->rt = rtree;
    return t;
}

TreeNode* insertNod(TreeNode* t, int cheie){
    if(t == NULL)
        return buildNod(cheie, NULL, NULL);
    if(cheie < t->elem)
        t->lt = insertNod(t->lt, cheie);
    else
        t->rt = insertNod(t->rt, cheie);
    return t;
}

void visit(TreeNode* t){
    printf("%d ", t->elem);
}

void preOrder(TreeNode* t){
    /*preordine, RSD*/
    if(t==NULL)
        return;
    visit(t);
    preOrder(t->lt);
    preOrder(t->rt);
}


int main(){
	TreeNode* root = NULL;
	int val;
	printf("Introdu elemente (Ctrl+D pentru terminare):\n");
    while(scanf("%d", &val) > 0 ){
        root = insertNod(root, val);
    }
	
	printf("Arbore preordine: ");
	preOrder(root);
	printf("\n");

	return 0;
	
}