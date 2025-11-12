#include <stdio.h>
#include <stdlib.h>

// Structura Min-Heap
typedef struct {
    int size;
    int maxHeapSize;
    int *elem;
} MinHeap;

// Inițializare Min-Heap
void PQInit(MinHeap *h, int maxSize) {
    h->size = 0;
    h->maxHeapSize = maxSize;
    h->elem = (int*)malloc(maxSize * sizeof(int));
}

// Filtrare în jos (pentru menținerea Min-Heap)
void SiftDown(MinHeap *h, int i, int N) {
    int minIndex = i;
    int leftChild = 2 * i + 1;
    int rightChild = 2 * i + 2;

    if (leftChild < N && h->elem[leftChild] < h->elem[minIndex])
        minIndex = leftChild;
    if (rightChild < N && h->elem[rightChild] < h->elem[minIndex])
        minIndex = rightChild;

    if (i != minIndex) {
        int temp = h->elem[i];
        h->elem[i] = h->elem[minIndex];
        h->elem[minIndex] = temp;
        SiftDown(h, minIndex, N);
    }
}

// Construirea unui Min-Heap dintr-un vector
void BuildMinHeap(MinHeap *h) {
    for (int i = h->size / 2 - 1; i >= 0; i--) {
        SiftDown(h, i, h->size);
    }
}

// Heapsort pe Min-Heap (Sortare crescătoare)
void HeapSort(int arr[], int N) {
    MinHeap h;
    h.size = N;
    h.elem = arr;

    // Construim movila inițială
    BuildMinHeap(&h);

    // Sortăm vectorul extrăgând minimul și plasând elementele la final
    for (int i = N - 1; i > 0; i--) {
        int temp = h.elem[0];
        h.elem[0] = h.elem[i];
        h.elem[i] = temp;
        SiftDown(&h, 0, i);
    }
}

// Afișare vector
void PrintArray(int arr[], int N) {
    for (int i = 0; i < N; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// Testare
int main() {
    int arr[] = {30, 10, 50, 20, 60, 40};
    int N = sizeof(arr) / sizeof(arr[0]);

    printf("Vectorul inițial:\n");
    PrintArray(arr, N);

    HeapSort(arr, N);

    printf("Vectorul sortat prin Heapsort (Min-Heap):\n");
    PrintArray(arr, N);

    return 0;
}
