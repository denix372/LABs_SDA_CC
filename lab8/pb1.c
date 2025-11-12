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

// Function to initialize the priority queue (heap)
void PQInit(APriQueue q, int maxSize) {
    q->size = 0;
    q->maxHeapSize = maxSize + 1;
    q->elem = (ItemType *)malloc(q->maxHeapSize * sizeof(ItemType));
}

// Helper function to get the parent index of a node
int Parent(int i) {
    return i / 2;
}

// Helper function to get the left child index of a node
int LeftChild(int i) {
    return 2 * i;
}

// Helper function to get the right child index of a node
int RightChild(int i) {
    return 2 * i + 1;
}

// Function to swap two elements in the heap
void Interschimba(ItemType *a, ItemType *b) {
    ItemType temp = *a;
    *a = *b;
    *b = temp;
}

// Function to maintain the heap property by sifting down an element
void SiftDown(APriQueue q, int i) {
    int maxIndex = i;
    int left = LeftChild(i);
    if ((left <= q->size) && (q->elem[maxIndex].prior < q->elem[left].prior)) {
        maxIndex = left;
    }
    int right = RightChild(i);
    if ((right <= q->size) && (q->elem[maxIndex].prior < q->elem[right].prior)) {
        if (q->elem[left].prior < q->elem[right].prior) {
            maxIndex = right;
        }
    }
    if (i != maxIndex) {
        Interschimba(&q->elem[maxIndex], &q->elem[i]);
        SiftDown(q, maxIndex);
    }
}

//Function to maintain the heap property by sifting up an element
void SiftUp(APriQueue q, int i) {
    while ((i > 1) && (q->elem[i].prior > q->elem[Parent(i)].prior)) {
        Interschimba(&q->elem[Parent(i)], &q->elem[i]);
        i = Parent(i);
    }
}

// Function to insert an element into the heap
void Insert(APriQueue q, ItemType element) {
    if (q->size == q->maxHeapSize) {
        printf("Error: Heap is full\n");
        return;
    }
    q->size = q->size + 1;
    q->elem[q->size] = element;
    SiftUp(q, q->size);
}

// Function to extract the maximum element from the heap
ItemType ExtractMax(APriQueue q) {
    if (q->size == 0) {
        printf("Error: Heap is empty\n");
        ItemType dummy = {-1, -1}; // Return a dummy value to indicate error
        return dummy;
    }

    ItemType result = q->elem[1];
    q->elem[1] = q->elem[q->size];
    q->size = q->size - 1;
    SiftDown(q, 1);
    return result;
}

// Function to change the priority of an element in the heap
void ChangePri(APriQueue q, int i, int new_p) {
    if (i < 1 || i > q->size) {
        printf("Error: Invalid index\n");
        return;
    }
    int old_p = q->elem[i].prior;
    q->elem[i].prior = new_p;
    if (new_p > old_p) {
        SiftUp(q, i);
    } else {
        SiftDown(q, i);
    }
}

// Function to print the heap
void PQPrint(APriQueue q) {
    if (q->size == 0) {
        printf("Priority queue is empty\n");
        return;
    }
    for (int i = 1; i <= q->size; i++) {
        printf("(%d, %d) ", q->elem[i].content, q->elem[i].prior);
    }
    printf("\n");
}

int main() {
    int maxSize = 10;
    APriQueue q = (APriQueue)malloc(sizeof(PriQueue));
    PQInit(q, maxSize);

    Insert(q, (ItemType){10, 12});
    Insert(q, (ItemType){20, 11});
    Insert(q, (ItemType){30, 13});
    Insert(q, (ItemType){40, 5});
    Insert(q, (ItemType){50, 6});
    Insert(q, (ItemType){60, 7});

    printf("Heap-ul inainte de insertie :\n");
    PQPrint(q);

    ItemType maxElem = ExtractMax(q);
    printf("Extragere element maxim: (%d, %d)\n", maxElem.content, maxElem.prior);
    printf("Heap-ul dupa extragere:\n");
    PQPrint(q);

    ChangePri(q, 2, 15);
    printf("Heap-ul dupa ce schimbam prioritatea elementului de la 2 la 15:\n");
    PQPrint(q);

    free(q->elem);
    free(q);

    return 0;
}