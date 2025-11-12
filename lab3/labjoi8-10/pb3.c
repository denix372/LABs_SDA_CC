#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    int x;
    struct Nod *next;
}Nod;

Nod *creeaza(){
    Nod *dummy= malloc(sizeof(Nod));
    dummy->next = NULL;
    return dummy;
}

void ins(Nod *lista, int x){
    Nod *nou = malloc(sizeof(Nod));
    nou -> x = x;
    nou -> next = lista -> next;
    lista->next = nou;
}

void insLast(Nod *lista, int x){
    Nod *nou = malloc(sizeof(Nod));
    nou -> x = x;
    Nod *p = lista;
    while(p->next!=NULL)
        p=p->next;
    nou -> next = p -> next;
    p->next = nou;
}

int elim(Nod *lista){
    Nod *p = lista->next;
    int rez = p->x;
    lista -> next = p->next;
    free(p);
    return rez;
}

Nod *cautare(Nod *lista, int d){
    Nod *p = lista -> next;
    while(p!=NULL && p->x !=d )
        p=p->next;
    return p;
}

int elimD(Nod *lista, int d){
    Nod *p= cautare(lista,d);
    Nod *prev=lista;
    while(prev->next != p)
        prev = prev -> next;
    prev->next= p -> next;
    free(p);
}

void afisare(Nod *lista){
    Nod *p=lista->next;
    while(p!=NULL) {
        printf("%d -> ", p->x);
        p = p -> next;
    }
    printf("NULL\n");
}

Nod *inversare(Nod *lista){
    Nod *p=lista -> next;
    Nod *prev = NULL;
    Nod *next = NULL;
    while(p!=NULL){
        next = p->next;
        p -> next = prev;
        prev = p;
        p = next;
    }
    lista -> next = prev;
    return lista;
}

void afisareElementMijloc(Nod *lista) {
    Nod *lent = lista->next; 
    Nod *rapid = lista->next; 

    while (rapid != NULL && rapid->next != NULL) {
        rapid = rapid->next->next; 
        lent = lent->next;         
    }

    if (lent != NULL)
        printf("Elementul din mijloc al listei este: %d\n", lent->x);
    else 
        printf("Lista este goală!\n");
    
}



int main(){
    Nod *lista=creeaza();
    int x;
    while(scanf("%d",&x)>0)
        ins(lista, x);
    afisare(lista);
    afisareElementMijloc(lista);
    return 0;

}