#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
	int x;
	struct Nod *next,*prev;
}Nod;

Nod *creeaza(){
	Nod *dummy = malloc(sizeof(Nod));
	dummy -> next = NULL;
	dummy -> prev = NULL;
	return dummy;
}

void ins(Nod *lista,int x){
	Nod *nou = malloc(sizeof(Nod));
	nou -> x = x;
	nou -> next = lista -> next;
	if(lista -> next != NULL)
		lista -> next -> prev = nou;
	lista -> next = nou;
}

void insLast(Nod *lista, int x){
	Nod *nou = malloc(sizeof(Nod));
	nou -> x = x;
	Nod *p = lista;
	while(p->next!=NULL)
		p=p->next;
	nou -> next = NULL ;
	nou -> prev = p;
	p -> next = nou;
}

 void elim(Nod *lista){
	Nod *p = lista -> next;
	lista -> next = p-> next;
	if(p->next!=NULL)
		p->next -> prev = lista;
	free(p);
 }

 void elimLast(Nod *lista){
	Nod *p = lista;
	Nod *prev = NULL;
	while(p->next){
		prev = p;
		p = p -> next;
	}

	if(p->prev != NULL)
		p->prev->next = NULL;
	free(p);
 }

 void afisare(Nod *lista){
	Nod *p = lista -> next;
	while(p){
		if(p->next) printf("%d <-> ", p->x);
		else printf("%d\n",p->x);
		p = p -> next;
	}
 }

 void afisareInv(Nod *lista) {
	Nod *t = lista;
	if (t->next == NULL) {
		printf("Lista este goală\n");
		return;
	}

	while (t->next != NULL)
		t = t->next;

	while (t->prev != NULL) {
		printf("%d <-> ", t->x);
		t = t->prev;
	}
	printf("%d", t->x);
	printf("\n");
}


 Nod *cautare(Nod *lista, int d){
	Nod *p=lista->next;
	while(p!=NULL && p->x!=d)
		p = p -> next;
	return p;
 }

void elimD(Nod *lista, int d) {
	Nod *p = cautare(lista, d);
	if (p == NULL) {
		printf("Elementul %d nu a fost găsit\n", d);
		return;
	}
	if (p->prev != NULL)
		p->prev->next = p->next;
	if (p->next != NULL)
		p->next->prev = p->prev;
	if (lista->next == p)
	   lista->next = p->next;
	free(p);
}

void insD(Nod *lista, int x, int d){
	Nod *p =cautare(lista,d);
	Nod *nou = malloc(sizeof(Nod));
	nou -> x = x;
	nou -> next = p -> next;
	nou -> prev = p;
	if(p-> next != NULL)
		p->next -> prev = nou;
	p -> next = nou;
}

void insPare(Nod *lista){
	Nod *p = lista->next;
	while(p->next!=NULL){
		if(p->x%2 == p->next->x%2){
			int media = (p->x + p->next->x)/2;
			insD(lista, media, p->x);
		}
		p = p-> next;
	}
}


 int main()
 {
	Nod *lista= creeaza();
	int x;
	while(scanf("%d",&x)>0)
		ins(lista,x);
	insPare(lista);
	afisareInv(lista);
 }