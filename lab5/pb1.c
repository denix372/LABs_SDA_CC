#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Nod{
    char s[50];
    struct Nod *next;
}Nod;

Nod *creeaza(){
    Nod *dummy = malloc(sizeof(Nod));
    dummy -> next = NULL;
    return dummy;
}

void enqueue(Nod *lista, char *s) //Similara cu push_last
{
    Nod *nou = malloc(sizeof(Nod));
    strcpy(nou->s,s);
    nou -> next = NULL;

    Nod *t = lista;
    while(t -> next != NULL)
        t = t -> next;
    t -> next = nou;
}

int dequeue(Nod *lista){ //similara cu pop
    if(lista -> next == NULL){
        printf("Nu mai exista apeluri de preluat\n");
        exit(1);
    }
    Nod *p= lista -> next;
    lista -> next = p-> next;
    free(p);
    return 1;
}

void afisare(Nod *lista){
    Nod *t = lista->next;
    while(t!=NULL){
        printf("%s\n", t -> s);
        t = t->next;
    }
}


int main()
{
    Nod *coada = creeaza();
    char s[50];
    while(fgets(s,50,stdin)){
        if( strstr(s,"call")){
            fgets(s,50,stdin);
            s[strcspn(s, "\n")] = '\0';

            enqueue(coada,s);
            printf("Apeluri in asteptare:\n");
            if(coada->next==NULL) printf("-\n");
            else afisare(coada);
        } 
        else if(strstr(s,"end")) {
                dequeue(coada);
            printf("Apeluri in asteptare:\n");
            if(coada->next==NULL) printf("-\n");
            else afisare(coada);
        } 
        else break;
    }
    return 0;
}