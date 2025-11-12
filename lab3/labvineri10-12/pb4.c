#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    int x;
    struct Nod *next, *prev;
}Nod;

Nod *creeaza(){
    Nod *dummy= malloc(sizeof(Nod));
    dummy->next = NULL;
    dummy->prev= NULL;
    return dummy;
}

void ins(Nod *lista, int x){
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
    nou -> next = NULL;
    nou -> prev = p;
    p->next = nou;
}

void elim(Nod *lista){
    Nod *p= lista->next;
    if(p!=NULL)
        p->next->prev= lista;
    lista -> next = p->next;
    free(p);
}

void elimLast(Nod *lista){
    Nod *p = lista;
    while(p->next!=NULL)
        p=p->next;
    if(p->prev!= NULL)
        p -> prev -> next = NULL;
    free(p);
}


void afisare(Nod *lista){
    Nod *p=lista->next;
    while(p!=NULL){
        printf("%d -> ", p->x);
        p= p-> next;
    }
    printf("NULL\n");
}

int gasesteNthMaiMare(Nod *lista, int m, int n) {
    Nod *p = lista->next; 
    int count = 0; 

    while (p != NULL) {
        if (p->x > m) {
            count++;
            if (count == n) 
                return p->x;
        }
        p = p->next;
    }
    return -1; 
}

int main(){
    int x;
    Nod *lista=creeaza();
    while(scanf("%d",&x)>0)
        ins(lista,x);
    afisare(lista);
    printf("%d ", gasesteNthMaiMare(lista, 10, 2));
    
}