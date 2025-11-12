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
    q->elem = (ItemType *)malloc((q->maxHeapSize) * sizeof(ItemType));
}

int PQEmpty(APrQueue q) {
    return q->size == 0;
}

void PQPrint(APrQueue q) {
    if (PQEmpty(q)) {
        printf("Coada de priorități este vida\n");
        return;
    }
    for (int i = 1; i <= q->size; i++) {
        printf("Element: %d, Prioritate: %d\n", q->elem[i].content, q->elem[i].prior);
    }
}

void SiftUp(APrQueue q, int i) {
    while (i > 1 && q->elem[i].prior > q->elem[i / 2].prior) {
        ItemType temp = q->elem[i];
        q->elem[i] = q->elem[i / 2];
        q->elem[i / 2] = temp;
        i = i / 2;
    }
}
void Insert(APrQueue q, ItemType x) {
    if (q->size == q->maxHeapSize) {
        printf("Eroare: heap plin!\n");
        return;
    }
    q->elem[++(q->size)] = x;
    SiftUp(q, q->size);
    printf("---- Coada dupa inserare ---- \n");
    PQPrint(q); 
    printf("\n");
}


void SiftDown(APrQueue q, int k, int N) {
    int j;
    ItemType t;
    while (2 * k <= N) {
        j = 2 * k;
        if ((j < N) && (q->elem[j].prior < q->elem[j + 1].prior)) j++;
        if (q->elem[k].prior > q->elem[j].prior) break;
        t = q->elem[k];
        q->elem[k] = q->elem[j];
        q->elem[j] = t;
        k = j;
    }
}


ItemType ExtractMax(APrQueue q) {
    if (PQEmpty(q)) {
        printf("Eroare: heap gol!\n");
        return (ItemType){-1, -1};
    }
    ItemType maxElem = q->elem[1];
    q->elem[1] = q->elem[q->size--];
    SiftDown(q, 1, q->size);
    printf("---- Coada dupa extragere ---- \n");
    PQPrint(q);
    printf("\n");
    return maxElem;
}
ItemType GetMax(APrQueue q) {
    if (PQEmpty(q)) {
        printf("Eroare: heap gol!\n");
        return (ItemType){-1, -1};
    }
    return q->elem[1];
}

ItemType GetMin(APrQueue q) {
    if (PQEmpty(q)) {
        printf("Eroare: heap gol!\n");
        return (ItemType){-1, -1};
    }

    ItemType minElem = q->elem[1];  // Presupunem că prima valoare este minimul
    for (int i = 2; i <= q->size; i++) {
        if (q->elem[i].prior < minElem.prior) {
            minElem = q->elem[i];
        }
    }
    return minElem;
}


void ChangePri(APrQueue q, int i, int new_p) {
    int old_p = q->elem[i].prior;
    q->elem[i].prior = new_p;
    if (new_p > old_p) {
        SiftUp(q, i);
    } else {
        SiftDown(q, i, q->size);
    }
}

void BuildPQ(APrQueue q, ItemType arr[], int n) {
    PQInit(q, n);
    for (int i = 0; i < n; i++) {
        q->elem[i + 1] = arr[i];
    }
    q->size = n;
    for (int i = n / 2; i >= 1; i--) {
        SiftDown(q, i, n);
    }
}

void heapSort(APrQueue q, int l, int r) {
    int k, N = r - l + 1;
    ItemType t;
    for (k = N / 2; k >= 1; k--) {
        SiftDown(q, k, N);
    }
    while (N > 1) {
        t = q->elem[l];
        q->elem[l] = q->elem[N];
        q->elem[N] = t;
        SiftDown(q, l, --N);
    }
}
int main() {
    int maxSize;
    APrQueue q = (APrQueue)malloc(sizeof(PrQueue));
    if (q == NULL) {
        printf("Eroare la alocarea memoriei\n");
        exit(1);
    }
    printf("Introduceti dimensiunea maxima a cozii de priorități = ");
    scanf("%d", &maxSize);
    printf("Dimensiunea maxima a cozii de priorități este %d \n", maxSize);
    PQInit(q, maxSize);

    // Inserare elemente
    Insert(q, (ItemType){10, 12});
    Insert(q, (ItemType){20, 11});
    Insert(q, (ItemType){30, 13});
    Insert(q, (ItemType){40, 5});
    Insert(q, (ItemType){50, 6});
    Insert(q, (ItemType){60, 7});

    printf("Conținut inițial:\n");
    PQPrint(q);

    // Extragere elemente
    printf("\nExtragem elementul cu prioritatea maximă:\n");
    ExtractMax(q);
    ExtractMax(q);
    ExtractMax(q);

    printf("\nConținut final după extrageri:\n");
    PQPrint(q);

    free(q->elem);
    free(q);

    return 0;
}
