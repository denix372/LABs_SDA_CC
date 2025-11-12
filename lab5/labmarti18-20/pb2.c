#include <stdio.h>
#include <stdlib.h>

typedef struct Nod{
    char x;
    struct Nod *next;
}Nod;

Nod *creeaza(){
    Nod *dummy = malloc(sizeof(Nod));
    dummy -> next = NULL;
    return dummy;
}

void push(Nod *lista, char x)
{
    Nod *nou = malloc( sizeof(Nod));
    nou -> x= x;
    nou -> next = lista -> next;
    lista -> next = nou;
}

int pop(Nod *lista)
{
    if(lista -> next == NULL){
        printf("lista e goala");
        return -1;
    }

    Nod *p= lista -> next;
    int rez= p-> x;
    lista -> next = p-> next;
    free(p);
    return rez;
}

void afisare(Nod *lista){
    Nod *t = lista->next;
    while(t!=NULL){
        printf("%c ", t -> x);
        t = t->next;
    }
    printf("\n");
}


int main()
{
    Nod *stiva = creeaza();
    char x;
    while(scanf("%c", &x) > 0)
    {
        if(x=='(') push(stiva,x);
        else if(x==')')
        {
            if(stiva->next==NULL)
            {
                printf("NU e corect");
                return 1;
            }
            else pop(stiva);
        }
    }
    printf("e corect");

    return 0;
}

