#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int content;
    int prior;
} ItemType;

typedef struct {
    long int maxHeapSize;
    long int size;
    ItemType *elem;
} PriQueue, *APriQueue;

void PQInit(APriQueue q, int maxSize) {
    q->size = 0;
    q->maxHeapSize = maxSize;
    q->elem = (ItemType*)malloc((maxSize + 1) * sizeof(ItemType));
}

int PQEmpty(APriQueue q) {
    return q->size == 0;
}

void SiftUp(APriQueue q, int i) {
    while (i > 1 && q->elem[i].prior > q->elem[i / 2].prior) {
        ItemType temp = q->elem[i];
        q->elem[i] = q->elem[i / 2];
        q->elem[i / 2] = temp;
        i = i / 2;
    }
}

void Insert(APriQueue q, ItemType x) {
    if (q->size == q->maxHeapSize) {
        printf("Eroare: heap plin!\n");
        return;
    }
    q->elem[++(q->size)] = x;
    SiftUp(q, q->size);
}

void SiftDown(APriQueue q, int i) {
    int maxIndex = i;
    int left = 2 * i;
    int right = 2 * i + 1;

    if (left <= q->size && q->elem[left].prior > q->elem[maxIndex].prior)
        maxIndex = left;

    if (right <= q->size && q->elem[right].prior > q->elem[maxIndex].prior)
        maxIndex = right;

    if (i != maxIndex) {
        ItemType temp = q->elem[i];
        q->elem[i] = q->elem[maxIndex];
        q->elem[maxIndex] = temp;
        SiftDown(q, maxIndex);
    }
}

ItemType ExtractMax(APriQueue q) {
    if (PQEmpty(q)) {
        printf("Eroare: heap gol!\n");
        return (ItemType){-1, -1};
    }
    ItemType maxElem = q->elem[1];
    q->elem[1] = q->elem[q->size--];
    SiftDown(q, 1);
    return maxElem;
}

ItemType GetMax(APriQueue q) {
    if (PQEmpty(q)) {
        printf("Eroare: heap gol!\n");
        return (ItemType){-1, -1};
    }
    return q->elem[1];
}

void ChangePri(APriQueue q, int i, int new_p) {
    int old_p = q->elem[i].prior;
    q->elem[i].prior = new_p;
    if (new_p > old_p) {
        SiftUp(q, i);
    } else {
        SiftDown(q, i);
    }
}

void BuildPQ(APriQueue q, ItemType arr[], int n) {
    PQInit(q, n);
    for (int i = 0; i < n; i++) {
        q->elem[i + 1] = arr[i];
    }
    q->size = n;
    for (int i = n / 2; i >= 1; i--) {
        SiftDown(q, i);
    }
}

void PQPrint(APriQueue q) {
    for (int i = 1; i <= q->size; i++) {
        printf("Element: %d, Prioritate: %d\n", q->elem[i].content, q->elem[i].prior);
    }
}

int main() {
    PriQueue heap;
    PQInit(&heap, 10);

    Insert(&heap, (ItemType){10, 5});
    Insert(&heap, (ItemType){20, 7});
    Insert(&heap, (ItemType){30, 9});
    Insert(&heap, (ItemType){40, 3});
    Insert(&heap, (ItemType){50, 6});

    printf("Heap initial:\n");
    PQPrint(&heap);

    ItemType maxElem = ExtractMax(&heap);
    printf("\nElement maxim extras: %d cu prioritate %d\n", maxElem.content, maxElem.prior);

    printf("\nHeap după extracție:\n");
    PQPrint(&heap);

    ChangePri(&heap, 2, 10);
    printf("\nHeap după modificarea priorității elementului de la poziția 2:\n");
    PQPrint(&heap);

    free(heap.elem);
    return 0;
}
