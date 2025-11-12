#include <stdio.h>
#include <stdlib.h>

typedef struct TreeNode{
	int elem;
	struct TreeNode *lt, *rt;
}TreeNode;

typedef struct Queue{
	TreeNode* elem;
	struct Queue *next;
}Queue;

Queue *front = NULL, *rear = NULL;

TreeNode* buildNod(int a, TreeNode* ltree, TreeNode* rtree){
	TreeNode* t = malloc(sizeof(TreeNode));
	t->elem = a;
	t->lt = ltree;
	t->rt = rtree;
	return t;
}

TreeNode* insertNode(TreeNode* t, int cheie){
	if(t == NULL)
		return buildNod(cheie, NULL, NULL);
	if(cheie < t->elem)
		t->lt = insertNode(t->lt, cheie);
	else t->rt = insertNode(t->rt, cheie);
	return t;
}

void enqueue(TreeNode* a){
	Queue* q = malloc(sizeof(Queue));
 	if(q == NULL) {
		printf("memorie insuficienta\n"); 
	return; 
	}
	q->elem= a; 
	q->next = NULL;

 	if(front == NULL && rear == NULL) { 
		front = rear = q;
		return; 
	}
 	rear->next = q;
 	rear = q;
}

TreeNode* dequeue(){
	Queue* q = front;
	TreeNode* t;
	if(front == NULL) {
	printf("coada vida\n");
	return NULL;
	}
 	t = front->elem;
 	if(front == rear)
		front = rear = NULL;
 	else front = front->next;
 	free(q);
 	return t;
}

void parcurgereNivel(TreeNode* tree){
	TreeNode* t;
	if(tree == NULL){
		printf("arbore vid\n");
		return;
	}
	front = rear = NULL;
	enqueue(tree);
	while(front != NULL){
		t = dequeue();
		printf("%d ",t->elem);
		if(t->lt != NULL) enqueue(t->lt);
		if(t->rt != NULL) enqueue(t->rt);
	}
}

int main(){
	TreeNode* root = NULL;
	int val;
	while(scanf("%d", &val)>0){
		root = insertNode(root, val);
	}

	 // Parcurgere în lățime
	printf("Parcurgere în lățime: ");
	parcurgereNivel(root);
	printf("\n");

	return 0;
}