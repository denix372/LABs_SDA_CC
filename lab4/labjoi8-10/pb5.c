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

Nod *cautare(Nod *lista, int d){
	Nod *p=lista->next;
	while(p!=NULL && p->x!=d)
		p = p -> next;
	return p;
 }

void elimD(Nod *lista, int d) {
	Nod *p = cautare(lista, d);
	if (p->prev != NULL)
		p->prev->next = p->next;
	if (p->next != NULL)
		p->next->prev = p->prev;
	if (lista->next == p)
	   lista->next = p->next;
	free(p);
}

void parcurgere(Nod *lista){ 
    Nod *p = lista -> next;
    while (p) {
        if (p->x % 2 == 0) {
            printf("%d ", p->x);
            p = p->next;
        } else {
            printf("%d ", p->x);
			int aux = p->x;
			Nod *temp = p->next;
            elimD(lista, p->x);
            p = temp; 
			int k=1;
			
			while(p->prev!=NULL && k!=aux){
				k++;
				printf("%d ",p->x);
				p = p -> prev;	
			}

        }
    }
    printf("\n");
}

int main(){
	Nod *lista= creeaza();
	int x;
	while(scanf("%d",&x)>0)
		insLast(lista,x);
	parcurgere(lista);
}