#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    int x;
    struct Nod *next;
}Nod;

Nod *creeaza(Nod *lista)
{
    lista = malloc(sizeof(Nod));
    lista->next = NULL;
    return lista;
}

void ins(Nod *lista, int x)
{
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;
    
    Nod *t = lista;
    while(t->next != NULL && t->next->x < x)
        t = t->next;
    nou->next = t->next;
    t->next = nou;
}

int elim(Nod *lista)
{
    Nod *p = lista->next;
    int rez = p->x;
    lista->next = p->next;
    free(p);
    return rez;
}

int elimLast(Nod *lista)
{
    if(lista->next == NULL)
    {
        printf("lista este goala\n");
        return -1;
    }
    Nod *p = lista;
    Nod *prev = NULL;
    while(p->next != NULL)
    {
        prev = p;
        p = p->next;
    }

    int rez = p->x;
    if(prev == NULL) lista->next = NULL;
    else prev->next = NULL;
    free(p);
    return rez;
}

Nod *cautare(Nod *lista, int x)
{
    Nod *p = lista;
    while(p != NULL && p->x != x)
        p = p->next;
    return p;
}

void afisare(Nod *lista)
{
    Nod *t = lista->next;
    while(t != NULL)
    {
        printf("%d -> ", t->x);
        t = t->next;
    }
    printf("NULL\n");
} 

void afisareInv(Nod *lista) {
    if (lista == NULL) return;
    if (lista->next != NULL) afisareInv(lista->next);
    else printf("NULL");
    if (lista->x != 0)  printf(" <- %d", lista->x);
    else printf("\n");
}

int main()
{
    Nod *lista = creeaza(lista);

    int x;
    while(scanf("%d", &x) > 0)
        ins(lista, x);

    afisare(lista);
    afisareInv(lista);

    elim(lista);
    elimLast(lista);
    afisare(lista);
    return 0;
}
