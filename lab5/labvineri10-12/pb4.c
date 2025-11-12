#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Nod {
    char mesaj[256];
    struct Nod *next;
} Nod;

Nod *creeaza() {
    Nod *dummy = malloc(sizeof(Nod));
    dummy->next = NULL;
    return dummy;
}

void xorCrypt(char mesaj[], char cheie) {
    for (int i = 0; mesaj[i] != '\0'; i++)
        mesaj[i] = mesaj[i] ^ cheie;
}

void enqueue(Nod *lista, char mesaj[], char cheie) {
    Nod *nou = malloc(sizeof(Nod));
    strcpy(nou->mesaj, mesaj);
    xorCrypt(nou->mesaj, cheie); 
    nou->next = NULL;

    Nod *t = lista;
    while (t->next != NULL)
        t = t->next;
    t->next = nou;
}

void dequeue(Nod *lista, char cheie) {
    if (lista->next == NULL) {
        printf("Coada este goală\n");
        return;
    }

    Nod *p = lista->next;
    xorCrypt(p->mesaj, cheie); 
    printf("Mesaj decriptat: %s\n", p->mesaj);
    lista->next = p->next;
    free(p);
}

void afisareCriptata(Nod *lista) {
    Nod *t = lista->next;
    while (t != NULL) {
        printf("%s\n", t->mesaj); 
        t = t->next;
    }
}

int main() {
    Nod *coada = creeaza();
    char cheie = 'K'; 
    char mesaj[256];

    printf("Adăugați mesaje în coadă (scrie 'stop' pentru a opri):\n");
    while (1) {
        fgets(mesaj, 256, stdin);
        mesaj[strcspn(mesaj, "\n")] = '\0';
        if (strcmp(mesaj, "stop") == 0) break;
        enqueue(coada, mesaj, cheie);
    }

    printf("\nMesajele criptate din coadă:\n");
    afisareCriptata(coada);

    printf("\nDecriptăm și afișăm mesajele:\n");
    while (coada->next != NULL)
        dequeue(coada, cheie);

    free(coada);
    return 0;
}
