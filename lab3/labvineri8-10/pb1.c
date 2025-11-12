#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    int x;
    struct Nod *next;
}Nod;

Nod *creeaza(){
    Nod *dummy = malloc( sizeof(Nod));
    dummy -> next = NULL;
    return dummy;
}

void ins(Nod *lista, int x){
    Nod *nou = malloc(sizeof(Nod));
    nou -> x = x;
    nou -> next = lista -> next;
    lista -> next = nou;
}

void insLast(Nod *lista, int x){
    Nod *nou = malloc(sizeof(Nod));
    nou -> x = x;
    Nod *p=lista;
    while(p ->next!=NULL)
        p=p->next;
    nou -> next = p-> next;
    p -> next = nou;   
}

int elim(Nod *lista){
    Nod *p = lista -> next;
    int rez = p->x;
    lista-> next = p -> next;
    free(p);
    return 1;
}

int elimLast(Nod *lista){
    Nod *p=lista;
    Nod *prev=NULL;
    while(p->next!=NULL) {
        prev = p;
        p=p->next;
    }
    int rez=p->x;
    if(prev==lista) lista->next = NULL;
    else prev -> next = NULL;
    free(p);
    return rez;
}

void afisare(Nod *lista){
    Nod *p= lista -> next;
    while(p!=NULL){
        printf("%d -> ", p->x);
        p=p->next;
    }
    printf("NULL\n");
}

void mijloc(Nod *lista){
    Nod *p=lista->next;
    Nod *t=lista->next;
    while(p!=NULL && p->next!=NULL){
        p=p->next -> next;
        t= t-> next;
    }
    printf("%d\n",t->x);
}

int main(){
    Nod *lista=creeaza();
    int x;
    while(scanf("%d",&x)>0)
        ins(lista,x);
    mijloc(lista);
    

}