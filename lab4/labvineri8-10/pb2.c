#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    int x;
    struct Nod *next;
}Nod;

Nod *creeaza(Nod *lista){
    lista = malloc( sizeof( Nod ) );
    lista -> next = lista; 
    return lista;
}

void ins(Nod *lista, int x)
{
    Nod *nou = malloc(sizeof(Nod));
    nou -> x = x;
    nou -> next = lista -> next;
    lista -> next = nou ;
}

Nod *cautare(Nod * lista, int x)
{
    Nod *t= lista->next;
    while( t->next != lista && t-> x != x )
        t= t-> next;
    if(t==lista) return NULL;
    return t;
}

int elim(Nod *lista)
{
    if(lista -> next == lista)
    {
        printf("lista e goala\n");
        return -1;
    }
    Nod *p = lista -> next;
    int rez = p->x;
    lista -> next = p-> next;
    free(p);
    return rez;
}

int elimLast(Nod *lista)
{
    Nod *p = lista ;
    Nod *prev= NULL;
    while(p -> next!= lista){
        prev= p;
        p= p-> next;
    }

    int rez = p -> x;
    if(prev == NULL) lista -> next =lista;
    else prev -> next = lista;
    free(p);
    return rez;
}

void elimD(Nod *lista, int d) {
    Nod *p = cautare(lista, d);
    if(!p) return;
    Nod *t = lista;
    while (t->next != p)
        t = t->next;
    t->next = p->next;
    free(p);
}

void afisare(Nod *lista)
{
    Nod *t= lista->next;
    do 
    {
        printf("%d -> ", t->x);
        t= t-> next;
    }while(t!= lista);
    printf("(inceput)\n");
}

void elimSeq(Nod *lista) {
    Nod *p = lista->next; 
    do {
        Nod *t = p->next;
        while (t != lista && p->x == t->x) {
            Nod *aux = t;
            t = t->next;
            p->next = t; 
            free(aux);
        }
        p = p->next;
    } while (p != lista); 
}


int main()
{
    int x;
    Nod *lista= creeaza(lista);

    while( scanf("%d",&x) > 0)
        ins(lista, x);
    elimSeq(lista);
    afisare(lista);

}