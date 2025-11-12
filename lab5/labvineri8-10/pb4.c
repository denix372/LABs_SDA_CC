#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Nod {
    char mesaj[256];       // Mesaj stocat ca array de caractere
    struct Nod *next;
} Nod;

Nod *creeaza() {
    Nod *dummy = malloc(sizeof(Nod));
    dummy->next = NULL;
    return dummy;
}

void enqueue(Nod *lista, const char *mesaj) {
    Nod *nou = malloc(sizeof(Nod));
    strcpy(nou->mesaj, mesaj); // Copierea mesajului în nod
    nou->next = NULL;

    Nod *t = lista;
    while (t->next != NULL)
        t = t->next;
    t->next = nou;
}

void dequeue(Nod *lista) {
    if (lista->next == NULL) {
        printf("Coada este goala\n");
        return;
    }

    Nod *p = lista->next;
    printf("Mesaj procesat: %s\n", p->mesaj); 
    lista->next = p->next;
    free(p);
}

void afisare(Nod *lista) {
    Nod *t = lista->next;
    while (t != NULL) {
        printf("%s\n", t->mesaj);
        t = t->next;
    }
}

int main() {
    Nod *coada = creeaza();
    char s[256];
    while(fgets(s,256,stdin)){
        if(!strstr(s,"stop") && !strstr(s,"send")){
            s[strcspn(s, "\n")] = '\0'; // Elimină linia nouă
            enqueue(coada,s);
            printf("------------------------\n");
            printf("Mesajele din coada sunt:\n");
            afisare(coada);
        }
        else if(strstr(s,"send")){
            dequeue(coada);
            printf("------------------------\n");
            printf("Mesajele din coada sunt:\n");
            afisare(coada);
        }
        else break;
    }
    return 0;
}
