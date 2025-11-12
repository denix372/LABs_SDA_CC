#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define H 13

/*Exemplu de continut pentru fisier asemnator cursului :
Somnoroase pasarele
Pe la cuiburi se aduna,
Se ascund in ramurele
Noapte buna !
Doar izvoarele suspina,
Pe cand codrul negru tace
Dorm si florile-n gradina
Dormi in pace !
Trece lebada pe ape
Intre trestii sa se culce
Fie-ti ingerii aproape,
Somnul dulce !
Peste-a noptii feerie
Se ridica mandra luna,
Totu-i vis si armonie
Noapte buna !
*/

typedef struct nod {
    char *cuv;
    int nr;
    struct nod *next;
} Nod;

typedef Nod* Map[H];

int hash(char *s) {
    int sum = 0;
    for (int i = 0; s[i] != '\0'; i++) {
        sum += (i + 1) * s[i];
    }
    return sum % H;
}

void initD(Map d) {
    for (int i = 0; i < H; i++) {
        d[i] = NULL;
    }
}

void printD(Map d) {
    for (int i = 0; i < H; i++) {
        Nod *p = d[i];
        while (p != NULL) {
            printf("%20s %4d\n", p->cuv, p->nr);
            p = p->next;
        }
    }
}

Nod* cautD(Map d, char *c) {
    int k = hash(c);
    Nod *p = d[k];
    while (p != NULL && strcmp(p->cuv, c) != 0) {
        p = p->next;
    }
    return p;
}

void putD(Map d, char *c, int nr) {
    int k = hash(c);
    Nod *p = cautD(d, c);
    if (p != NULL) {
        p->nr = nr;
    } else {
        Nod *pn = (Nod*) malloc(sizeof(Nod));
        pn->cuv = strdup(c);
        pn->nr = nr;
        pn->next = d[k];
        d[k] = pn;
    }
}

int getD(Map d, char *c) {
    Nod *p = cautD(d, c);
    return (p != NULL) ? p->nr : 0;
}

int main() {
    char numef[100], buf[128], *q;
    Map dc;
    int nra;
    FILE *f;

    printf("Introduceti numele fisierului: ");
    scanf("%s", numef);

    f = fopen(numef, "r");
    if (!f) {
        printf("Nu s-a putut deschide fisierul %s!\n", numef);
        return 1;
    }

    initD(dc);

    while (fscanf(f, "%s", buf) == 1) {
        q = strdup(buf);
        nra = getD(dc, q);
        putD(dc, q, nra + 1);
    }

    fclose(f);
    printD(dc);

    return 0;
}
