#include <stdio.h>
#include <stdlib.h>

// Structura Min-Heap
typedef struct {
    int maxHeapSize; 
    int size;
    int *elem; 
} MinHeap;

// Inițializare Min-Heap
void PQInit(MinHeap *h, int maxSize) {
    h->size = 0;
    h->maxHeapSize = maxSize;
    h->elem = (int*)malloc(maxSize * sizeof(int));
}

// Verificare dacă heap-ul este gol
int PQEmpty(MinHeap *h) {
    return h->size == 0;
}

// Funcția de filtrare în sus (pentru menținerea proprietății de heap)
void SiftUp(MinHeap *h, int i) {
    while (i > 0 && h->elem[i] < h->elem[(i - 1) / 2]) {
        // Schimbă cu părintele dacă este mai mic
        int temp = h->elem[i];
        h->elem[i] = h->elem[(i - 1) / 2];
        h->elem[(i - 1) / 2] = temp;
        i = (i - 1) / 2;
    }
}

// Inserare element în Min-Heap
void Insert(MinHeap *h, int x) {
    if (h->size == h->maxHeapSize) {
        printf("Heap plin!\n");
        return;
    }
    h->size++;
    h->elem[h->size - 1] = x;
    SiftUp(h, h->size - 1);
}

// Funcția de filtrare în jos
void SiftDown(MinHeap *h, int i) {
    int minIndex = i;
    int leftChild = 2 * i + 1;
    int rightChild = 2 * i + 2;

    if (leftChild < h->size && h->elem[leftChild] < h->elem[minIndex])
        minIndex = leftChild;
    if (rightChild < h->size && h->elem[rightChild] < h->elem[minIndex])
        minIndex = rightChild;

    if (i != minIndex) {
        int temp = h->elem[i];
        h->elem[i] = h->elem[minIndex];
        h->elem[minIndex] = temp;
        SiftDown(h, minIndex);
    }
}

// Extrage minimul din Min-Heap
int ExtractMin(MinHeap *h) {
    if (h->size == 0) {
        printf("Heap gol!\n");
        return -1;
    }
    int minElem = h->elem[0];
    h->elem[0] = h->elem[h->size - 1];
    h->size--;
    SiftDown(h, 0);
    return minElem;
}

// Returnează minimul fără a-l elimina
int GetMin(MinHeap *h) {
    return h->size == 0 ? -1 : h->elem[0];
}

// Eliberare memorie
void FreeHeap(MinHeap *h) {
    free(h->elem);
}

int main() {
    MinHeap h;
    PQInit(&h, 10);
    
    Insert(&h, 5);
    Insert(&h, 2);
    Insert(&h, 8);
    Insert(&h, 1);
    Insert(&h, 9);
    
    printf("Minimul este: %d\n", GetMin(&h));   // 1
    printf("Extragem minimul: %d\n", ExtractMin(&h)); // 1
    printf("Minimul după extragere: %d\n", GetMin(&h)); // 2

    FreeHeap(&h);
    return 0;
}
