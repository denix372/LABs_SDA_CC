#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode{
	int elem;
	struct TreeNode *lt, *rt;
}TreeNode;


TreeNode *buildNod(int a, TreeNode* ltree, TreeNode* rtree){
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

TreeNode* insertNodIterativ(TreeNode* t, int cheie){
	TreeNode *nod, *parent, *t1 = t;
	nod = buildNod(cheie, NULL, NULL);
	if(t == NULL)
		return nod;
	while(t!= NULL){
		parent = t;
		if(cheie < t->elem)
			t = t->lt;
		else t = t->rt;
	}
	if(cheie < parent->elem)
		parent->lt = nod;
	else parent->rt = nod;
	return t1;
}

TreeNode* cautaNod(TreeNode* t, int cheie){
	if(t == NULL) return NULL;
	if(t->elem == cheie) return t;
	if(cheie < t->elem)
		return cautaNod(t->lt, cheie);
	return cautaNod(t->rt, cheie);
}

TreeNode* cautaNodIterativ(TreeNode* t, int cheie){
	while(t!= NULL){
		if(t->elem == cheie)
			return t;
		if(cheie < t->elem) t = t->lt;
		else t = t->rt;
	}
	return NULL;
}

TreeNode* findMin(TreeNode* t){
	if(t == NULL)
		return NULL;
	if(t->lt == NULL) return t;
	return findMin(t->lt);
}

TreeNode* findMax(TreeNode* t){
	while(t!=NULL && t->rt != NULL)
		t = t->rt;
	return t;
}

void visit(TreeNode* t){
	printf("%d \n", t->elem);
}

void inOrder(TreeNode* t){
	/*inordine, SRD*/
	if(t==NULL)
		return;
	inOrder(t->lt);
	visit(t);
	inOrder(t->rt);
}

int main(){
	TreeNode* root = NULL;
	int val;
	printf("Introdu elemente (Ctrl+D pentru terminare):\n");
    while(scanf("%d", &val) > 0 ){
        root = insertNod(root, val);
    }
	
	printf("Arbore inordine: ");
	inOrder(root);
	printf("\n");

	int key=37;
	if(cautaNod(root, key))
		printf("Elementul %d a fost găsit.\n", key);
	else
		printf("Elementul %d NU a fost găsit.\n", key);

	printf("Minimul arborelui: %d\n", findMin(root)->elem);
	printf("Maximul arborelui: %d\n", findMax(root)->elem);

	return 0;
	
}