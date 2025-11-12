#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct NodAVL {
    int cheie;
    struct NodAVL* stanga;
    struct NodAVL* dreapta;
    int inaltime;
} NodAVL;

int getInaltime(NodAVL* nod) {
    if (nod == NULL)
        return 0;
    return nod->inaltime;
}

int getBalanta(NodAVL* nod) {
    if (nod == NULL)
        return 0;
    return getInaltime(nod->stanga) - getInaltime(nod->dreapta);
}

NodAVL* creeazaNod(int cheie) {
    NodAVL* nod = (NodAVL*)malloc(sizeof(NodAVL));
    nod->cheie = cheie;
    nod->stanga = NULL;
    nod->dreapta = NULL;
    nod->inaltime = 1;
    return nod;
}


NodAVL* rotatieDreapta(NodAVL* y) {
    NodAVL* x = y->stanga;
    NodAVL* T2 = x->dreapta;

    x->dreapta = y;
    y->stanga = T2;

    y->inaltime = 1 + fmax(getInaltime(y->stanga), getInaltime(y->dreapta));
    x->inaltime = 1 + fmax(getInaltime(x->stanga), getInaltime(x->dreapta));

    return x;
}


NodAVL* rotatieStanga(NodAVL* x) {
    NodAVL* y = x->dreapta;
    NodAVL* T2 = y->stanga;

    y->stanga = x;
    x->dreapta = T2;

    x->inaltime = 1 + fmax(getInaltime(x->stanga), getInaltime(x->dreapta));
    y->inaltime = 1 + fmax(getInaltime(y->stanga), getInaltime(y->dreapta));

    return y;
}

NodAVL* inserare(NodAVL* radacina, int cheie) {
    if (radacina == NULL)
        return creeazaNod(cheie);

    if (cheie < radacina->cheie)
        radacina->stanga = inserare(radacina->stanga, cheie);
    else if (cheie > radacina->cheie)
        radacina->dreapta = inserare(radacina->dreapta, cheie);
    else
        return radacina;

    radacina->inaltime = 1 + 
        fmax(getInaltime(radacina->stanga), getInaltime(radacina->dreapta));
    int balance = getBalanta(radacina);

    if (balance > 1 && cheie < radacina->stanga->cheie)
        return rotatieDreapta(radacina);
    if (balance < -1 && cheie > radacina->dreapta->cheie)
        return rotatieStanga(radacina);
    if (balance > 1 && cheie > radacina->stanga->cheie) {
        radacina->stanga = rotatieStanga(radacina->stanga);
        return rotatieDreapta(radacina);
    }
    if (balance < -1 && cheie < radacina->dreapta->cheie) {
        radacina->dreapta = rotatieDreapta(radacina->dreapta);
        return rotatieStanga(radacina);
    }

    return radacina;
}

void afisareInordine(NodAVL* radacina) {
    if (radacina != NULL) {
        afisareInordine(radacina->stanga);
        printf("%d ", radacina->cheie);
        afisareInordine(radacina->dreapta);
    }
}

int main() {
    NodAVL* radacina = NULL;

    radacina = inserare(radacina, 10);
    radacina = inserare(radacina, 20);
    radacina = inserare(radacina, 30);
    radacina = inserare(radacina, 40);
    radacina = inserare(radacina, 50);
    radacina = inserare(radacina, 25);

    printf("Afisare arbore AVL in ordine: ");
    afisareInordine(radacina);
    printf("\n");

    return 0;
}
