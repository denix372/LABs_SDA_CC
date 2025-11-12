#include <stdio.h>
#include <stdlib.h>

// Structura Max-Heap
typedef struct {
    int maxHeapSize;
    int size;
    int *elem;
} MaxHeap;

// Inițializare Max-Heap
void PQInit(MaxHeap *h, int maxSize) {
    h->size = 0;
    h->maxHeapSize = maxSize;
    h->elem = (int*)malloc(maxSize * sizeof(int));
}

// Verificare dacă heap-ul este gol
int PQEmpty(MaxHeap *h) {
    return h->size == 0;
}

// Funcția de filtrare în sus (pentru menținerea proprietății de heap)
void SiftUp(MaxHeap *h, int i) {
    while (i > 0 && h->elem[i] > h->elem[(i - 1) / 2]) {
        // Schimbă cu părintele dacă este mai mare
        int temp = h->elem[i];
        h->elem[i] = h->elem[(i - 1) / 2];
        h->elem[(i - 1) / 2] = temp;
        i = (i - 1) / 2;
    }
}

// Inserare element în Max-Heap
void Insert(MaxHeap *h, int x) {
    if (h->size == h->maxHeapSize) {
        printf("Heap plin!\n");
        return;
    }
    h->size++;
    h->elem[h->size - 1] = x;
    SiftUp(h, h->size - 1);
}

// Funcția de filtrare în jos
void SiftDown(MaxHeap *h, int i) {
    int maxIndex = i;
    int leftChild = 2 * i + 1;
    int rightChild = 2 * i + 2;

    if (leftChild < h->size && h->elem[leftChild] > h->elem[maxIndex])
        maxIndex = leftChild;
    if (rightChild < h->size && h->elem[rightChild] > h->elem[maxIndex])
        maxIndex = rightChild;

    if (i != maxIndex) {
        int temp = h->elem[i];
        h->elem[i] = h->elem[maxIndex];
        h->elem[maxIndex] = temp;
        SiftDown(h, maxIndex);
    }
}

// Extrage maximul din Max-Heap
int ExtractMax(MaxHeap *h) {
    if (h->size == 0) {
        printf("Heap gol!\n");
        return -1;
    }
    int maxElem = h->elem[0];
    h->elem[0] = h->elem[h->size - 1];
    h->size--;
    SiftDown(h, 0);
    return maxElem;
}

// Returnează maximul fără a-l elimina
int GetMax(MaxHeap *h) {
    return h->size == 0 ? -1 : h->elem[0];
}

// Eliberare memorie
void FreeHeap(MaxHeap *h) {
    free(h->elem);
}

int main() {
    MaxHeap h;
    PQInit(&h, 10);
    
    Insert(&h, 5);
    Insert(&h, 15);
    Insert(&h, 8);
    Insert(&h, 20);
    Insert(&h, 9);
    
    printf("Maximul este: %d\n", GetMax(&h));   // 20
    printf("Extragem maximul: %d\n", ExtractMax(&h)); // 20
    printf("Maximul după extragere: %d\n", GetMax(&h)); // 15

    FreeHeap(&h);
    return 0;
}
