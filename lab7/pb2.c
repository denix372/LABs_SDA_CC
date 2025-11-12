#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct Nod {
    int cheie;
    struct Nod* stanga;
    struct Nod* dreapta;
} Nod;

Nod* creeazaNod(int cheie) {
    Nod* nod = (Nod*)malloc(sizeof(Nod));
    nod->cheie = cheie;
    nod->stanga = NULL;
    nod->dreapta = NULL;
    return nod;
}

Nod* rotatieDreapta(Nod* x) {
    Nod* y = x->stanga;
    x->stanga = y->dreapta;
    y->dreapta = x;
    return y;
}

Nod* rotatieStanga(Nod* x) {
    Nod* y = x->dreapta;
    x->dreapta = y->stanga;
    y->stanga = x;
    return y;
}

Nod* splay(Nod* radacina, int cheie) {
    if (!radacina || radacina->cheie == cheie)
        return radacina;

    if (cheie < radacina->cheie) {
        if (!radacina->stanga)
            return radacina;

        if (cheie < radacina->stanga->cheie) {
            radacina->stanga->stanga = splay(radacina->stanga->stanga, cheie);
            radacina = rotatieDreapta(radacina);
        } else if (cheie > radacina->stanga->cheie) {
            radacina->stanga->dreapta = splay(radacina->stanga->dreapta, cheie);
            if (radacina->stanga->dreapta)
                radacina->stanga = rotatieStanga(radacina->stanga);
        }

        return radacina->stanga ? rotatieDreapta(radacina) : radacina;
    } else { 
        if (!radacina->dreapta)
            return radacina;

        if (cheie < radacina->dreapta->cheie) {
            radacina->dreapta->stanga = splay(radacina->dreapta->stanga, cheie);
            if (radacina->dreapta->stanga)
                radacina->dreapta = rotatieDreapta(radacina->dreapta);
        } else if (cheie > radacina->dreapta->cheie) {
            radacina->dreapta->dreapta = splay(radacina->dreapta->dreapta, cheie);
            radacina = rotatieStanga(radacina);
        }

        return radacina->dreapta ? rotatieStanga(radacina) : radacina;
    }
}

Nod* inserare(Nod* radacina, int cheie) {
    if (!radacina)
        return creeazaNod(cheie);

    radacina = splay(radacina, cheie);

    if (radacina->cheie == cheie)
        return radacina;

    Nod* nodNou = creeazaNod(cheie);

    if (cheie < radacina->cheie) {
        nodNou->dreapta = radacina;
        nodNou->stanga = radacina->stanga;
        radacina->stanga = NULL;
    } else {
        nodNou->stanga = radacina;
        nodNou->dreapta = radacina->dreapta;
        radacina->dreapta = NULL;
    }

    return nodNou;
}

void afisareInordine(Nod* radacina) {
    if (radacina) {
        afisareInordine(radacina->stanga);
        printf("%d ", radacina->cheie);
        afisareInordine(radacina->dreapta);
    }
}

int main() {
    Nod* radacina = NULL;

    radacina = inserare(radacina, 10);
    radacina = inserare(radacina, 20);
    radacina = inserare(radacina, 30);
    radacina = inserare(radacina, 40);
    radacina = inserare(radacina, 50);
    radacina = inserare(radacina, 25);

    printf("Afisare arbore splay in ordine: ");
    afisareInordine(radacina);
    printf("\n");

    return 0;
}
