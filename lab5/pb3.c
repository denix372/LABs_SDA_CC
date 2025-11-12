#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

typedef struct Nod {
    char c;
    struct Nod *next;
} Nod;

Nod *creeaza() {
    Nod *dummy = malloc(sizeof(Nod));
    dummy->next = NULL;
    return dummy;
}

void push(Nod *lista, char c) {
    Nod *nou = malloc(sizeof(Nod));
    nou->c = c;
    nou->next = lista->next;
    lista->next = nou;
}

char pop(Nod *lista) {
    if (lista->next == NULL) {
        printf("Stiva este goală\n");
        return '\0';
    }

    Nod *p = lista->next;
    char rez = p->c;
    lista->next = p->next;
    free(p);
    return rez;
}

int precedenta(char op) {
    if (op == '^') return 3;
    if (op == '*' || op == '/') return 2;
    if (op == '+' || op == '-') return 1;
    return 0;
}

void infixToPostfix(char *expresie) {
    Nod *stiva = creeaza();
    char rezultat[100];
    int k = 0;

    for (int i = 0; expresie[i] != '\0'; i++) {
        char c = expresie[i];

        if (isdigit(c) || isalpha(c))  rezultat[k++] = c;
        else if (c == '(') push(stiva, c);
        else if (c == ')'){
            while (stiva->next != NULL && stiva->next->c != '(') 
                rezultat[k++] = pop(stiva);
            pop(stiva); }
        else {
            while (stiva->next != NULL && precedenta(stiva->next->c) >= precedenta(c)) 
                rezultat[k++] = pop(stiva);
            push(stiva, c);
        }
    }

    while (stiva->next != NULL) 
        rezultat[k++] = pop(stiva);
    rezultat[k] = '\0';

    printf("Forma postfixată: %s\n", rezultat);
}

int main() {
    char expresie[100];
    printf("Introduceți expresia infixată: ");
    scanf("%s", expresie);

    infixToPostfix(expresie);

    return 0;
}
