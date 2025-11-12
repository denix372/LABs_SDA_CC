#include <stdio.h>
#include <stdlib.h>

struct nod {
	int valoare;
	struct nod *stanga, *dreapta;
};

struct nod* creazaNod(int item) {
	struct nod* temp = (struct nod*)malloc(sizeof(struct nod));
	temp->valoare = item;
	temp->stanga = temp->dreapta = NULL;
	return temp;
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
int echilibrat(struct nod *radacina) {
    if (radacina == NULL)
        return 0;

    int hStanga = echilibrat(radacina->stanga);
    if (hStanga == -1) return -1; // deja dezechilibrat

    int hDreapta = echilibrat(radacina->dreapta);
    if (hDreapta == -1) return -1; // deja dezechilibrat

    if (abs(hStanga - hDreapta) > 1)
        return -1; // dezechilibrat

    return (hStanga > hDreapta ? hStanga : hDreapta) + 1; // returnăm înălțimea
}


//2)
int height(struct nod *t) {
	if (t == NULL)
		return -1;
	int hLeft = height(t->stanga);
	int hRight = height(t->dreapta);
	if(hLeft > hRight)
		return hLeft +1;
	return hRight + 1;
}

int frunze(struct nod *t){
	if(t==NULL)
		return 0;
	int count = frunze(t->stanga);
	count += frunze(t->dreapta);
	if(t->stanga ==  NULL && t->dreapta == NULL)
		count += 1;
	return count;
}

struct nod *findLCA(struct nod *t, int val1, int val2){
	if(t==NULL)
		return t;
	if( val1 <t-> valoare   && val2 < t-> valoare )
		return findLCA(t->stanga, val1, val2);
	else if( val1 > t-> valoare   && val2 > t-> valoare )
		return findLCA(t->dreapta, val1, val2);
	else return t;
}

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
	radacina = adaugaNod(radacina, 20);
	radacina = adaugaNod(radacina, 40);
	radacina = adaugaNod(radacina, 70);
	radacina = adaugaNod(radacina, 60);
	radacina = adaugaNod(radacina, 80);
	
	printf("Parcurgerea inordine: \n");
	inordine(radacina);
	printf("\n");

	if(echilibrat(radacina)>-1)
		printf("Arborele este echilibrat\n");
	else printf("Arborele NU este echilibrat\n");

	printf("Inaltimea arborelui este: %d\n", height(radacina));
	printf("Nr de frunze este: %d\n", frunze(radacina));
	printf("Lca-ul lui 20 si 40 este: %d\n", findLCA(radacina,20,40)->valoare);

	return 0;
}
