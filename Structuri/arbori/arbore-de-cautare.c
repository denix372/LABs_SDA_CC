#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode {
	int elem;
	struct TreeNode *lt, *rt;
} TreeNode;

typedef struct Queue {
	TreeNode *elem;
	struct Queue *next;
	struct Queue *front, *rear;
} Queue;

TreeNode *buildNod(int a, TreeNode *ltree, TreeNode *rtree) {
	TreeNode *t = malloc(sizeof(TreeNode));
	t->elem = a;
	t->lt = ltree;
	t->rt = rtree;
	return t;
}

TreeNode *insertNod(TreeNode *t, int cheie) {
	if (t == NULL)
		return buildNod(cheie, NULL, NULL);
	if (cheie < t->elem)
		t->lt = insertNod(t->lt, cheie);
	else
		t->rt = insertNod(t->rt, cheie);
	return t;
}

TreeNode *cauta(TreeNode *t, int cheie) {
	if (t == NULL) return t;
	if (t->elem == cheie) return t;
	if (cheie < t->elem) return cauta(t->lt, cheie);
	return cauta(t->rt, cheie);
}

TreeNode *cautaNodIterativ(TreeNode *t, int cheie){
    while(t!=NULL){
        if(t->elem == cheie)
            return t;
        if(cheie < t->elem) 
            t = t->lt;
        else t = t->rt;
    }
    return NULL;
}

TreeNode *findMin(TreeNode *t) {
	if (t == NULL)
		return NULL;
	else {
		if (t->lt == NULL) return t;
		return findMin(t->lt);
	}
}

TreeNode *findMax(TreeNode *t) {
	while (t && t->rt) t = t->rt;
	return t;
}

TreeNode *deleteNod(TreeNode *t, int cheie) {
	if (t == NULL) return t;

	if (cheie < t->elem)
		t->lt = deleteNod(t->lt, cheie);
	else if (cheie > t->elem)
		t->rt = deleteNod(t->rt, cheie);
	else {
		if (t->lt == NULL) {
			TreeNode *temp = t->rt;
			free(t);
			return temp;
		} else if (t->rt == NULL) {
			TreeNode *temp = t->lt;
			free(t);
			return temp;
		}
		TreeNode *temp = findMin(t->rt);
		t->elem = temp->elem;
		t->rt = deleteNod(t->rt, temp->elem);
	}
	return t;
}

void visit(TreeNode *t) { 
	printf("%d ", t->elem); 
}

void preOrder(TreeNode *t) {
	if (t == NULL) return;
	visit(t);
	preOrder(t->lt);
	preOrder(t->rt);
}

void inOrder(TreeNode *t) {
	if (t == NULL) return;
	inOrder(t->lt);
	visit(t);
	inOrder(t->rt);
}

void postOrder(TreeNode *t) {
	if (t == NULL) return;
	postOrder(t->lt);
	postOrder(t->rt);
	visit(t);
}

// ----

Queue *createQueue() {
	Queue *q = malloc(sizeof(Queue));
	q->front = q->rear = NULL;
	return q;
}

void enqueue(Queue *q, TreeNode *node) {
	Queue *newNode = malloc(sizeof(Queue));
	newNode->elem = node;
	newNode->next = NULL;

	if (q->rear == NULL) {
		q->front = q->rear = newNode;
		return;
	}
	q->rear->next = newNode;
	q->rear = newNode;
}

TreeNode *dequeue(Queue *q) {
	if (q->front == NULL) {
		printf("Coada este vidă\n");
		return NULL;
	}

	Queue *temp = q->front;
	TreeNode *node = temp->elem;
	q->front = q->front->next;

	if (q->front == NULL) q->rear = NULL;

	free(temp);
	return node;
}

void parcurgereNivel(TreeNode *root) {
	if (root == NULL) return;
	Queue *q = createQueue();
	enqueue(q, root);

	while (q->front != NULL) {
		TreeNode *t = dequeue(q);
		printf("%d ", t->elem);
		if (t->lt) enqueue(q, t->lt);
		if (t->rt) enqueue(q, t->rt);
	}
}

TreeNode *findLCA(TreeNode *root, int val1, int val2) {
	if (root == NULL) return NULL;

	if (val1 < root->elem && val2 < root->elem)
		return findLCA(root->lt, val1, val2);
	if (val2 > root->elem && val2 > root->elem)
		return findLCA(root->rt, val1, val2);

	return root;
}

int inaltime(TreeNode *root) {
	if (root == NULL) return -1;

	int a = inaltime(root->lt);
	int b = inaltime(root->rt);

	if(a > b) return a;
	else return b;
}

int frunze(TreeNode *root) {
	if (root == NULL) return 0;
	if (root->lt == NULL && root->rt == NULL) 
		return 1;
	return frunze(root->lt) + frunze(root->rt);
}


int main() {
	TreeNode *root = NULL;
	int val;

	printf("Introdu elemente (Ctrl+D pentru terminare):\n");
	while (scanf("%d", &val) == 1) {
		root = insertNod(root, val);
	}

	printf("\nParcurgeri:\n");
	printf("Inordine: ");
	inOrder(root);
	printf("\nPreordine: ");
	preOrder(root);
	printf("\nPostordine: ");
	postOrder(root);
	printf("\nPe nivel (latime): ");
	parcurgereNivel(root);

	int key = 5;
	if (cauta(root, key))
		printf("\nElementul %d a fost găsit.\n", key);
	else
		printf("\nElementul %d NU a fost găsit.\n", key);

	printf("Minimul arborelui: %d\n", findMin(root)->elem);
	printf("Maximul arborelui: %d\n", findMax(root)->elem);

	deleteNod(root, 4);
	printf("Arborele dupa sterge, preordine: ");
	preOrder(root);
	printf("\n");

	printf("Lca intre 2 5 este: %d\n", findLCA(root, 2, 5)->elem);
	printf("inaltime: %d\n", inaltime(root));
	printf("frunze: %d\n", frunze(root));

	return 0;
}
