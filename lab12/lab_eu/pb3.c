#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define H 13

typedef struct nod {
    char *cuv;
    int nr;
    struct nod *next;
} Nod;

typedef Nod *Map[H];

// functie de dispersie
int hash(char *s) {
    int i, sum = 0;
    for (i = 0; i < strlen(s); i++)
        sum = sum + (i + 1) * s[i];
    return sum % H;
}

// initializare tabela de dispersie
void initD(Map d) {
    int i;
    for (i = 0; i < H; i++) d[i] = NULL;
}

// afisare dictionar (lista dupa lista)
// pentru fiecare cuvant din text se afiseaza numarul de
// aparitii al cuvantului din text
void printD(Map d) {
    int i;
    Nod *p;
    for (i = 0; i < H; i++) {
        p = d[i];
        while (p != NULL) {
            printf("%20s %4d\n", p->cuv, p->nr);
            p = p->next;
        }
    }
}

// cautare (localizare) cuvant in dictionar
// pozitia cheii c in tabela de dispersie este aflata folosind
// functia de dispersie
Nod *cautD(Map d, char *c) {
    int k = hash(c);
    Nod *p = d[k];
    while (p != NULL && strcmp(p->cuv, c))
        p = p->next;
    return p;
}

// adauga o pereche cheie-valoare in dictionar
// pozitia cheii c in tabela de dispersie este aflata folosind
// functia de dispersie
void putD(Map d, char *c, int nr) {
    Nod *p, *pn;
    int k = hash(c);

    if ((p = cautD(d, c)) != NULL)
        p->nr = nr;
    else {  
        pn = (Nod *)malloc(sizeof(Nod));
        pn->cuv = c;
        pn->nr = nr;
        pn->next = d[k];
        d[k] = pn;
    }
}

// extrage valoarea asociata unei chei date
int getD(Map d, char *c) {
    Nod *p;
    if ((p = cautD(d, c)) != NULL)
        return p->nr;
    else
        return 0;
}

// citire cuvinte, creare si afisare lista de cuvinte
int main() {
    char numef[20], buf[128], *q;
    Map dc;
    int nra;
    FILE *f;
    
    printf("Introduceti numele fisierului: ");
    scanf("%s", numef);
    f = fopen(numef, "r");
    initD(dc);

    while (fscanf(f, "%s", buf) > 0) {
        q = strdup(buf);
        nra = getD(dc, q);
        if (nra == 0)
            putD(dc, q, 1); 
        else
            putD(dc, q, nra + 1);
    }
    printD(dc);
}