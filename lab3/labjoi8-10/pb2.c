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

Nod *indiciSecvPare(Nod *lista, int k) {
    Nod *p = lista->next;
    int lung = 0, indx = -1, crt = 1;
    Nod *lista_indx = creeaza();
    for(p=lista->next; p!=NULL ; p=p->next)
    {
        if ((p->x) % 2 == 0) { 
            if (indx == -1) indx = crt -1;
            lung++;
        } else {
            if (lung >= k) {
                insLast(lista_indx, indx);
            }
            indx = -1; 
            lung = 0;  
        }
        crt++;
    }
    if (lung >= k) {
        insLast(lista_indx, indx);
        insLast(lista_indx, crt - 1);
    }
    return lista_indx;
}


int main(){
    Nod *lista=creeaza();
    int x;
    while(scanf("%d",&x)>0)
        ins(lista, x);
    afisare(lista);
    afisare( indiciSecvPare(lista, 3));
    return 0;

}