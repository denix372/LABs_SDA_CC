#include <stdio.h>
#include <stdlib.h>

struct nod {
	int valoare;
	struct nod *stanga, *dreapta;
};

struct lista {
    int valoare;
    struct lista *prev, *next;
};

struct nod* creazaNod(int item) {
	struct nod* temp = (struct nod*)malloc(sizeof(struct nod));
	temp->valoare = item;
	temp->stanga = temp->dreapta = NULL;
	return temp;
}

struct lista* creazaNodLista(int item) {
    struct lista* temp = (struct lista*)malloc(sizeof(struct lista));
    temp->valoare = item;
    temp->prev = temp->next = NULL;
    return temp;
}

void convertToList(struct nod* radacina, struct lista** head, struct lista** tail) {
    if (radacina == NULL) return;

    // Parcurgere inordine: stânga -> rădăcină -> dreapta
    convertToList(radacina->stanga, head, tail);

    struct lista* nou = creazaNodLista(radacina->valoare);
    if (*tail == NULL) {
        *head = *tail = nou;
    } else {
        (*tail)->next = nou;
        nou->prev = *tail;
        *tail = nou;
    }

    convertToList(radacina->dreapta, head, tail);
}

// parcurgere inordine
void inordine(struct nod* radacina) {
	if (radacina != NULL) {
		inordine(radacina->stanga);
		printf("%d ", radacina->valoare);
		inordine(radacina->dreapta);
	}
}

struct nod* adaugaNod(struct nod* nod, int valoare) {
	if (nod == NULL)
		return creazaNod(valoare);
	if (valoare < nod->valoare)
		nod->stanga = adaugaNod(nod->stanga, valoare);
	else
		nod->dreapta = adaugaNod(nod->dreapta, valoare);
	return nod;
}

struct nod* nodCuValoareMinima(struct nod* nod) {
	struct nod* curent = nod;
	while (curent && curent->stanga != NULL)
		curent = curent->stanga;
	return curent;
}

struct nod* stergeNod(struct nod* radacina, int valoare) {
	if (radacina == NULL)
		return radacina;
	if (valoare < radacina->valoare)
		radacina->stanga = stergeNod(radacina->stanga, valoare);
	else if (valoare > radacina->valoare)
		radacina->dreapta = stergeNod(radacina->dreapta, valoare);
	// daca radacina are valoarea pe care o cautam
	else {
		if (radacina->stanga == NULL) {
			struct nod* temp = radacina->dreapta;
			free(radacina);
			return temp;
		} else if (radacina->dreapta == NULL) {
			struct nod* temp = radacina->stanga;
			free(radacina);
			return temp;
		}
		// nod cu copil in partea stanga, cat si la dreapta. Gaseste elementul
		// din subarborele drept care are cea mai mica valoare
		struct nod* temp = nodCuValoareMinima(radacina->dreapta);
		radacina->valoare = temp->valoare;
		radacina->dreapta = stergeNod(radacina->dreapta, temp->valoare);
	}
	return radacina;
}

//1)
int suntIdentici(struct nod *arb1, struct nod *arb2) {
    if (arb1 == NULL && arb2 == NULL)
        return 1; // Ambele sunt goale, deci sunt identici

    if (arb1 == NULL || arb2 == NULL)
        return 0; // Unul este gol, celălalt nu → nu sunt identici

    if (arb1->valoare != arb2->valoare)
        return 0; // Valorile diferă → nu sunt identici

    return suntIdentici(arb1->stanga, arb2->stanga) &&
           suntIdentici(arb1->dreapta, arb2->dreapta);
}

//2)
int suntSimetrici(struct nod *stanga, struct nod *dreapta) {
    if (stanga == NULL && dreapta == NULL)
        return 1; // Ambele sunt goale → simetrici

    if (stanga == NULL || dreapta == NULL)
        return 0; // Unul este gol, celălalt nu → nu sunt simetrici

    if (stanga->valoare != dreapta->valoare)
        return 0; // Valorile diferă → nu sunt simetrici

    //Aici e diferenta
    return suntSimetrici(stanga->stanga, dreapta->dreapta) &&
           suntSimetrici(stanga->dreapta, dreapta->stanga);
}

int esteSimetric(struct nod *radacina) {
    if (radacina == NULL)
        return 1; // Arbore gol → simetric

    return suntSimetrici(radacina->stanga, radacina->dreapta);
}

// Funcție pentru afișarea listei dublu înlănțuite
void afiseazaLista(struct lista* head) {
    while (head != NULL) {
        printf("%d ", head->valoare);
        head = head->next;
    }
    printf("\n");
}


//4)

void kCelMaiMic(struct nod* radacina, int k, int *contor, int *rezultat) {
    if (radacina == NULL || *contor >= k)
        return;

    // Parcurgere inordine
    kCelMaiMic(radacina->stanga, k, contor, rezultat);

    (*contor)++;
    if (*contor == k) {
        *rezultat = radacina->valoare;
        return;
    }

    kCelMaiMic(radacina->dreapta, k, contor, rezultat);
}

int gasesteKCelMaiMic(struct nod* radacina, int k) {
    int contor = 0, rezultat = -1;
    kCelMaiMic(radacina, k, &contor, &rezultat);
    return rezultat;
}

/*Sauu cu quickSelect 
struct nod* kCelMaiMicQuickselect(struct nod* radacina, int k) {
    if (radacina == NULL)
        return NULL;

    int numarStanga = (radacina->stanga != NULL) ? radacina->stanga->numarNoduri : 0;

    if (k == numarStanga + 1)
        return radacina;
    else if (k <= numarStanga)
        return kCelMaiMicQuickselect(radacina->stanga, k);
    else
        return kCelMaiMicQuickselect(radacina->dreapta, k - numarStanga - 1);
} */

int main() {
	/* Consideram urmatorul arbore binar
		 50
		/  \
	   30  70
	  / \  / \
	20 40 60 80 */
	struct nod* radacina = NULL;
    radacina = adaugaNod(radacina, 50);
    radacina = adaugaNod(radacina, 30);
    radacina = adaugaNod(radacina, 70);
    radacina = adaugaNod(radacina, 20);
    radacina = adaugaNod(radacina, 40);
    radacina = adaugaNod(radacina, 60);
    radacina = adaugaNod(radacina, 80);

	printf("Parcurgerea inordine: \n");
	inordine(radacina);
	printf("\n");

     struct nod* arb2 = NULL;

    arb2 = adaugaNod(arb2, 50);
    arb2 = adaugaNod(arb2, 30);
    arb2 = adaugaNod(arb2, 70);

    if (suntIdentici(radacina, arb2))
        printf("Arborii sunt identici.\n");
    else
        printf("Arborii NU sunt identici.\n");

    if(esteSimetric(radacina))
        printf("Arborele este simetric\n");
    else
        printf("Arborele NU este simetric\n");

    struct lista* head = NULL;
    struct lista* tail = NULL;

    convertToList(radacina, &head, &tail);

    printf("Lista dublu înlănțuită (inordine):\n");
    afiseazaLista(head);

    printf("Al %d-lea c m mic el este:%d\n", 3, gasesteKCelMaiMic(radacina,3));
    printf("Al %d-lea c m mic el este:%d\n", 4, gasesteKCelMaiMic(radacina,4));

	return 0;
}
