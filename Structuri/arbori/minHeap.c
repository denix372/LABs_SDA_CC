#include <stdio.h>
#include <stdlib.h>

typedef int Item;

typedef struct {
    Item content;
    int prior;
} ItemType;

typedef struct {
    long int maxHeapSize;
    long int size;
    ItemType *elem;
} PrQueue, *APrQueue;

void PQInit(APrQueue q, int maxSize) {
    q->size = 0;
    q->maxHeapSize = maxSize + 1;
    q->elem = malloc((q->maxHeapSize) * sizeof(ItemType));
}

int PQEmpty(APrQueue q) {
    return q->size == 0;
}

void SiftUp(APrQueue q, int i) {
    // !!!!! Pentru min-heap, condiția de comparare se inversează (< în loc de >)
    while(i > 1 && q->elem[i].prior < q->elem[i / 2].prior) { //!!!!!!!
        ItemType temp = q->elem[i];
        q->elem[i] = q->elem[i / 2];
        q->elem[i / 2] = temp;
        i = i / 2;
    }
}

void Insert(APrQueue q, ItemType x) {
    if(q->size == q->maxHeapSize - 1) {  // corectăm limita (elementele sunt indexate de la 1)
        printf("Eroare: heap plin\n");
        return;
    }
    q->elem[++(q->size)] = x;
    SiftUp(q, q->size);
}

void SiftDown(APrQueue q, int k, int N) {
    int j;
    ItemType t;
    while(2 * k <= N) {
        j = 2 * k;
        // !!!!! Pentru min-heap, alegem copilul cu valoarea minimă: semnul '>' în loc de '<'
        if((j < N) && (q->elem[j].prior > q->elem[j + 1].prior)) //!!!!!!!
            j++;
        // !!!!! Pentru min-heap, daca elementul părinte este deja mai mic sau egal decât cel al copilului, nu se face schimbul
        if(q->elem[k].prior <= q->elem[j].prior) //!!!!!!!
            break;
        t = q->elem[k];
        q->elem[k] = q->elem[j];
        q->elem[j] = t;
        k = j;
    }
}

// !!!!! Pentru min-heap, funcția se denumește ExtractMin (extragerea minimului, nu maximului)
ItemType ExtractMin(APrQueue q) { //!!!!!!!
    if(PQEmpty(q)) {
        printf("Eroare: heap gol\n");
        return (ItemType){-1, -1};
    }
    ItemType minElem = q->elem[1]; //!!!!!!!
    q->elem[1] = q->elem[q->size--];
    SiftDown(q, 1, q->size);
    return minElem;
}

// !!!!! Pentru min-heap, rădăcina (indexul 1) conține elementul minim
ItemType GetMinHeap(APrQueue q) { //!!!!!!!
    if(PQEmpty(q)) {
        printf("Eroare: heap gol\n");
        return (ItemType){-1, -1};
    }
    return q->elem[1]; //!!!!!!!
}

// !!!!! Pentru min-heap, în schimbarea priorității, dacă noua valoare este mai mică (nu mai mare ca la max-heap), se face SiftUp
void ChangePri(APrQueue q, int i, int new_p) {
    int old_p = q->elem[i].prior;
    q->elem[i].prior = new_p;
    if(new_p < old_p)  //!!!!!!!
        SiftUp(q, i);
    else    
        SiftDown(q, i, q->size); //!!!!!!!
}

void BuildPQ(APrQueue q, ItemType arr[], int n) {
    PQInit(q, n);
    for(int i = 0; i < n; i++)
        q->elem[i + 1] = arr[i];
    q->size = n;
    for(int i = n/2; i >= 1; i--)
        SiftDown(q, i, n);
}

void heapSort(APrQueue q, int l, int r) {
    int k, N = r - l + 1;
    ItemType t;
    for(k = N/2; k >= 1; k--) 
        SiftDown(q, k, N);

    while(N > 1) {
        t = q->elem[l];
        q->elem[l] = q->elem[N];
        q->elem[N] = t;
        SiftDown(q, l, --N);
    }
}

void JoinPQs(APrQueue q1, APrQueue q2, APrQueue qRes) {
    qRes->size = q1->size + q2->size;
    for (int i = 1; i <= q1->size; i++)
        qRes->elem[i] = q1->elem[i];
    for (int i = 1; i <= q2->size; i++)
        qRes->elem[q1->size + i] = q2->elem[i];
    for (int i = qRes->size / 2; i >= 1; i--)
        SiftDown(qRes, i, qRes->size);
}

void PQPrint(APrQueue q) {
    if(PQEmpty(q)) {
        printf("Coada de prioritati este vida\n");
        return;
    }
    for(int i = 1; i <= q->size; i++)
        printf("Elementul %d, Prioritate: %d\n", q->elem[i].content, q->elem[i].prior);
}

int main() {
    int maxSize;
    printf("Introduceti dimensiunea maxima a cozii de priorități = ");
    scanf("%d", &maxSize);
    printf("Dimensiunea maxima a cozii de priorități este %d\n", maxSize);

    // Test pentru o coadă de priorități: q (acum, min-heap)
    APrQueue q = malloc(sizeof(PrQueue));
    if (q == NULL) {
        printf("Eroare la alocarea memoriei\n");
        exit(1);
    }
    PQInit(q, maxSize);

    // Inserare elemente în coada q
    Insert(q, (ItemType){10, 12});
    Insert(q, (ItemType){20, 11});
    Insert(q, (ItemType){30, 13});
    Insert(q, (ItemType){40, 5});
    Insert(q, (ItemType){50, 6});
    Insert(q, (ItemType){60, 7});

    printf("\nConținut inițial al cozii q (min-heap):\n");
    PQPrint(q);

    // Test ExtractMin (extragerea minimului)
    ItemType extr = ExtractMin(q); //!!!!!!!
    printf("\nElement extras (ExtractMin): %d cu prioritate %d\n", extr.content, extr.prior);
    PQPrint(q);

    // Test GetMinHeap (rădăcina min-heap-ului)
    ItemType minElem = GetMinHeap(q); //!!!!!!!
    printf("\nMinimul curent din q: %d cu prioritate %d\n", minElem.content, minElem.prior);

    // Test ChangePri: modificăm prioritatea elementului de la poziția 2 la 15
    printf("\nModificăm prioritatea elementului de la poziția 2 la 15:\n");
    ChangePri(q, 2, 15);
    PQPrint(q);

    // Test heapSort
    heapSort(q, 1, q->size);
    printf("\nConținutul cozii q după heapSort (sortat):\n");
    PQPrint(q);

    // Test JoinPQs: creare două cozi separate (q1 și q2) și unirea lor într-o coadă qRes
    APrQueue q1 = malloc(sizeof(PrQueue));
    APrQueue q2 = malloc(sizeof(PrQueue));
    APrQueue qRes = malloc(sizeof(PrQueue));
    if (q1 == NULL || q2 == NULL || qRes == NULL) {
        printf("Eroare la alocarea memoriei\n");
        exit(1);
    }
    
    // Inițializăm q1 și q2 cu capacitatea "maxSize"
    PQInit(q1, maxSize);
    PQInit(q2, maxSize);

    // Inserare elemente în q1
    Insert(q1, (ItemType){100, 20});
    Insert(q1, (ItemType){200, 15});
    Insert(q1, (ItemType){300, 25});
    // Inserare elemente în q2
    Insert(q2, (ItemType){400, 10});
    Insert(q2, (ItemType){500, 30});
    Insert(q2, (ItemType){600, 18});

    printf("\nCoada q1:\n");
    PQPrint(q1);
    printf("\nCoada q2:\n");
    PQPrint(q2);

    // Pentru qRes, alocăm suficient spațiu pentru ambele cozi -> maxSize * 2 este sigur
    PQInit(qRes, maxSize * 2);
    // Unirea cozilor q1 și q2 în qRes
    JoinPQs(q1, q2, qRes);
    printf("\nCoada rezultată după unirea q1 și q2 (qRes):\n");
    PQPrint(qRes);

    // Eliberare memorie
    free(q->elem);  free(q);
    free(q1->elem); free(q1);
    free(q2->elem); free(q2);
    free(qRes->elem); free(qRes);

    return 0;
}
