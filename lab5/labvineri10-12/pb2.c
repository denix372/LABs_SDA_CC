#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

typedef struct Nod {
    int x;
    struct Nod *next;
} Nod;

Nod *creeaza() {
    Nod *dummy = malloc(sizeof(Nod));
    dummy->next = NULL;
    return dummy;
}

void push(Nod *lista, int x) {
    Nod *nou = malloc(sizeof(Nod));
    nou->x = x;
    nou->next = lista->next;
    lista->next = nou;
}

int pop(Nod *lista) {
    if (lista->next == NULL) {
        printf("Stiva este goală\n");
        return -1;
    }

    Nod *p = lista->next;
    int rez = p->x;
    lista->next = p->next;
    free(p);
    return rez;
}

int evalueazaExpresia(char expresie[]) {
    Nod *stiva = creeaza();
    int i = 0;
    while (expresie[i] != '\0') {
        if (isdigit(expresie[i])) 
            push(stiva, expresie[i] - '0');
        else if (expresie[i] == '+' || expresie[i] == '-' || expresie[i] == '*') {
            int b = pop(stiva);
            int a = pop(stiva);

            int rezultat = 0;
            if (expresie[i] == '+')
                rezultat = a + b;
            else if (expresie[i] == '-') 
                rezultat = a - b;
            else if (expresie[i] == '*') 
                rezultat = a * b;
            push(stiva, rezultat);
        }
        i++;
    }
    int rezultatFinal = pop(stiva);
    free(stiva);
    return rezultatFinal;
}

int main() {
    char expresie[] = "234*+";
    printf("Rezultatul expresiei este: %d\n", evalueazaExpresia(expresie));
    return 0;
}
