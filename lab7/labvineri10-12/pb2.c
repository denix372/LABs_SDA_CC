#include <stdio.h>
#include <stdlib.h>

// Structura Max-Heap
typedef struct {
    int size;
    int maxHeapSize;
    int *elem;
} MaxHeap;

// Inițializare Max-Heap
void PQInit(MaxHeap *h, int maxSize) {
    h->size = 0;
    h->maxHeapSize = maxSize;
    h->elem = (int*)malloc(maxSize * sizeof(int));
}

// Filtrare în jos pentru Max-Heap
void SiftDown(MaxHeap *h, int i, int N) {
    int maxIndex = i;
    int leftChild = 2 * i + 1;
    int rightChild = 2 * i + 2;

    if (leftChild < N && h->elem[leftChild] > h->elem[maxIndex])
        maxIndex = leftChild;
    if (rightChild < N && h->elem[rightChild] > h->elem[maxIndex])
        maxIndex = rightChild;

    if (i != maxIndex) {
        int temp = h->elem[i];
        h->elem[i] = h->elem[maxIndex];
        h->elem[maxIndex] = temp;
        SiftDown(h, maxIndex, N);
    }
}

// Construirea unui Max-Heap
void BuildMaxHeap(MaxHeap *h) {
    for (int i = h->size / 2 - 1; i >= 0; i--) {
        SiftDown(h, i, h->size);
    }
}

// Heapsort pe Max-Heap (Sortare descrescătoare)
void HeapSort(int arr[], int N) {
    MaxHeap h;
    h.size = N;
    h.elem = arr;

    // Construim movila inițială
    BuildMaxHeap(&h);

    // Sortăm vectorul extrăgând maximul și plasând elementele la final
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
    int arr[] = {10, 20, 30, 40, 50, 60};
    int N = sizeof(arr) / sizeof(arr[0]);

    printf("Vectorul inițial:\n");
    PrintArray(arr, N);

    HeapSort(arr, N);

    printf("Vectorul sortat prin Heapsort (Max-Heap):\n");
    PrintArray(arr, N);

    return 0;
}
