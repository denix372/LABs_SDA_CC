#include <stdio.h>
#include <stdlib.h>

//METODA 1: Folosing arbori AVL (Adelson-Velsky & Landis)

// Structura unui nod AVL
typedef struct TreeNode {
	int elem;
	int height;
	struct TreeNode *lt, *rt;
} TreeNode, *TTree;

// Funcție pentru calcularea înălțimii
int height(TreeNode* t) {
	return t ? t->height : 0;
}

// Funcție pentru calcularea balansului unui nod
int getBalance(TreeNode* t) {
	return t ? height(t->lt) - height(t->rt) : 0;
}

// Crearea unui nod nou
TreeNode* buildNod(int elem) {
	TreeNode* t = malloc(sizeof(TreeNode));
	t->elem = elem;
	t->lt = t->rt = NULL;
	t->height = 1;
	return t;
}

// Rotație dreapta
TreeNode* rotateRight(TreeNode* y) {
	TreeNode* x = y->lt;
	TreeNode* T2 = x->rt;

	x->rt = y;
	y->lt = T2;

	y->height = 1 + (height(y->lt) > height(y->rt) ? height(y->lt) : height(y->rt));
	x->height = 1 + (height(x->lt) > height(x->rt) ? height(x->lt) : height(x->rt));

	return x;
}

// Rotație stânga
TreeNode* rotateLeft(TreeNode* x) {
	TreeNode* y = x->rt;
	TreeNode* T2 = y->lt;

	y->lt = x;
	x->rt = T2;

	x->height = 1 + (height(x->lt) > height(x->rt) ? height(x->lt) : height(x->rt));
	y->height = 1 + (height(y->lt) > height(y->rt) ? height(y->lt) : height(y->rt));

	return y;
}

// Inserare nod cu echilibrare
TreeNode* insertNod(TreeNode* root, int elem) {
	if (!root)
		return buildNod(elem);

	if (elem < root->elem)
		root->lt = insertNod(root->lt, elem);
	else if (elem > root->elem)
		root->rt = insertNod(root->rt, elem);
	else
		return root;

	root->height = 1 + (height(root->lt) > height(root->rt) ? height(root->lt) : height(root->rt));

	int balance = getBalance(root);

	if (balance > 1 && elem < root->lt->elem)
		return rotateRight(root);
	
	if (balance < -1 && elem > root->rt->elem)
		return rotateLeft(root);
	
	if (balance > 1 && elem > root->lt->elem) {
		root->lt = rotateLeft(root->lt);
		return rotateRight(root);
	}
	
	if (balance < -1 && elem < root->rt->elem) {
		root->rt = rotateRight(root->rt);
		return rotateLeft(root);
	}

	return root;
}

// Traversare inordine
void inOrder(TreeNode* root) {
	if (root) {
		inOrder(root->lt);
		printf("%d ", root->elem);
		inOrder(root->rt);
	}
}

// Funcția main pentru test
int main() {
	TTree root = NULL;
	

	int values[] = {10, 20, 30, 40, 50, 25};
	for (int i = 0; i < 6; i++)
		root = insertNod(root, values[i]);

	printf("Arbore in inordine: ");
	inOrder(root);
	printf("\n");

	return 0;
}
