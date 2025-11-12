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

void Insert(APrQueue q, ItemType x) {
    if (q->size == q->maxHeapSize)
        exit(1);
    ++(q->size);
    q->elem[q->size] = x;
}

void SiftDown(APrQueue q, int k, int N) {
    int j;
    ItemType t;
    while (2 * k <= N) {
        j = 2 * k;
        if ((j < N) && (q->elem[j].prior < q->elem[j + 1].prior))
            j++;
        if (q->elem[k].prior > q->elem[j].prior)
            break;
        t = q->elem[k];
        q->elem[k] = q->elem[j];
        q->elem[j] = t;
        k = j;
    }
}

void heapSort(APrQueue q, int l, int r) {
    int k, N = r - l + 1;
    ItemType t;
    for (k = N / 2; k >= 1; k--)
        SiftDown(q, k, N);
    while (N > 1) {
        t = q->elem[l];
        q->elem[l] = q->elem[N];
        q->elem[N] = t;
        SiftDown(q, l, --N);
    }
}

void PQPrint(APrQueue q) {
    int i;
    if (q->size == 0) {
        printf("Coada de prioritati este vida\n");
        return;
    }
    for (i = 1; i <= q->size; i++)
        printf(" %d %d\n", q->elem[i].content, q->elem[i].prior);
}

int main() {
    int maxSize;
    APrQueue q = (APrQueue)malloc(sizeof(PrQueue));
    if (q == NULL) {
        printf("Eroare la alocarea memoriei\n");
        exit(1);
    }
    printf("Introduceti dimensiunea maxima a cozii de prioritati = ");
    scanf("%d", &maxSize);
    printf("Dimensiunea maxima a cozii de prioritati este %d \n", maxSize);
    printf("Initializez\n");

    PQInit(q, maxSize);
    Insert(q, (ItemType){10, 12});
    Insert(q, (ItemType){20, 11});
    Insert(q, (ItemType){30, 13});
    Insert(q, (ItemType){40, 5});
    Insert(q, (ItemType){50, 6});
    Insert(q, (ItemType){60, 7});
    printf("Continut initial\n");
    PQPrint(q);
    heapSort(q, 1, q->size);
    printf("Continut final\n");
    PQPrint(q);
    free(q->elem);
    free(q);

    return 0;
}