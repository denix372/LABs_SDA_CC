#include <stdio.h>
#include <stdlib.h>

typedef int (*CompF)(int, int);

typedef struct heap{
	int memorie, nrElem;
	int *v;
	CompF comp;
}Heap;

Heap* InitHeap(int memorie, CompF comp);

// Initialize a new heap with given memory size and comparison function
Heap* InitHeap(int memorie, CompF comp) {
    Heap *h = (Heap *)malloc(sizeof(Heap));
    if (!h) {
        printf("Error allocating memory for heap\n");
        return NULL;
    }
    
    h->memorie = memorie;
    h->nrElem = 0;
    h->comp = comp;
    
    // Allocate memory for the array
    h->v = (int *)malloc(memorie * sizeof(int));
    if (!h->v) {
        printf("Error allocating memory for heap array\n");
        free(h);
        return NULL;
    }
    
    return h;
}

// Min-heap comparison function (returns 1 if x < y, 0 otherwise)
int minHeap(int x, int y) {
    return x < y;
}

// Max-heap comparison function (returns 1 if x > y, 0 otherwise)
int maxHeap(int x, int y) {
    return x > y;
}

// Helper function to get the parent index
int parent(int i) {
    return (i - 1) / 2;
}

// Helper function to get the left child index
int leftChild(int i) {
    return 2 * i + 1;
}

// Helper function to get the right child index
int rightChild(int i) {
    return 2 * i + 2;
}

// Heapify function (sift down) to maintain heap property
void heapify(Heap *h, int i) {
    int left = leftChild(i);
    int right = rightChild(i);
    int largest = i;
    
    // Find the largest (or smallest based on comp function) among i, left, and right
    if (left < h->nrElem && h->comp(h->v[left], h->v[largest]))
        largest = left;
    
    if (right < h->nrElem && h->comp(h->v[right], h->v[largest]))
        largest = right;
    
    // If the largest is not the current element, swap and recurse
    if (largest != i) {
        int temp = h->v[i];
        h->v[i] = h->v[largest];
        h->v[largest] = temp;
        heapify(h, largest);
    }
}

void buildHeap(Heap *h) {
    for (int i = h->nrElem / 2 - 1; i >= 0; i--) {
        heapify(h, i);
    }
}

// Sift up function for heap insertion
void siftUp(Heap *h, int i) {
    while (i > 0 && h->comp(h->v[i], h->v[parent(i)])) {
        // Swap if parent doesn't satisfy heap property
        int temp = h->v[i];
        h->v[i] = h->v[parent(i)];
        h->v[parent(i)] = temp;
        // Move up to parent
        i = parent(i);
    }
}

// Insert an element into the heap
void InsertHeap(Heap *h, int elem) {
    // Check if heap is full
    if (h->nrElem >= h->memorie) {
        printf("Heap is full. Cannot insert more elements.\n");
        return;
    }
    
    // Add element at the end of the heap
    h->v[h->nrElem] = elem;
    // Increment element count
    h->nrElem++;
    // Maintain heap property by sifting up the new element
    siftUp(h, h->nrElem - 1);
}

// Extract the top element (min or max) from the heap
int ExtractHeap(Heap *h) {
    // Check if heap is empty
    if (h->nrElem <= 0) {
        printf("Heap is empty. Cannot extract.\n");
        return -1; // Error value
    }
    
    // Get the root element (min or max)
    int root = h->v[0];
    
    // Replace root with the last element
    h->v[0] = h->v[h->nrElem - 1];
    // Decrease element count
    h->nrElem--;
    
    // Maintain heap property by heapifying the root
    if (h->nrElem > 0) {
        heapify(h, 0);
    }
    
    return root;
}

// Get the top element without removing it
int GetTop(Heap *h) {
    if (h->nrElem <= 0) {
        printf("Heap is empty.\n");
        return -1; // Error value
    }
    return h->v[0];
}

// Print the heap elements (for debugging)
void printHeap(Heap *h) {
    if (h->nrElem == 0) {
        printf("Heap is empty.\n");
        return;
    }
    
    printf("Heap elements: ");
    for (int i = 0; i < h->nrElem; i++) {
        printf("%d ", h->v[i]);
    }
    printf("\n");
}

// Change the priority (value) of an element at index i
void ChangePriority(Heap *h, int i, int newValue) {
    if (i < 0 || i >= h->nrElem) {
        printf("Invalid index.\n");
        return;
    }
    
    int oldValue = h->v[i];
    h->v[i] = newValue;
    
    // If new value satisfies comp with old value, sift up, else heapify
    if (h->comp(newValue, oldValue)) {
        siftUp(h, i);
    } else {
        heapify(h, i);
    }
}

// Extract a specific element from the heap (not necessarily the top)
int ExtractElement(Heap *h, int i) {
    if (i < 0 || i >= h->nrElem) {
        printf("Invalid index.\n");
        return -1; // Error value
    }
    
    int elem = h->v[i];
    
    // Replace with the last element
    h->v[i] = h->v[h->nrElem - 1];
    h->nrElem--;
    
    // Rebuild heap property
    if (i < h->nrElem) {
        // Check if we need to sift up or down
        if (i > 0 && h->comp(h->v[i], h->v[parent(i)])) {
            siftUp(h, i);
        } else {
            heapify(h, i);
        }
    }
    
    return elem;
}

// Join two heaps into a new one
Heap* JoinHeaps(Heap *h1, Heap *h2) {
    // Create a new heap with combined capacity
    Heap *result = InitHeap(h1->memorie + h2->memorie, h1->comp);
    if (!result) return NULL;
    
    // Copy elements from both heaps
    for (int i = 0; i < h1->nrElem; i++) {
        result->v[result->nrElem++] = h1->v[i];
    }
    
    for (int i = 0; i < h2->nrElem; i++) {
        result->v[result->nrElem++] = h2->v[i];
    }
    
    // Build heap property
    buildHeap(result);
    
    return result;
}

// Free the heap memory
void freeHeap(Heap **h) {
    if (*h) {
        if ((*h)->v) {
            free((*h)->v);
        }
        free(*h);
        *h = NULL;
    }
}

// Sample main function to test the heap implementation
int main() {
    // Initialize a min heap
    Heap *minH = InitHeap(10, minHeap);
    if (!minH) {
        printf("Failed to initialize min heap\n");
        return 1;
    }
    
    printf("Inserting elements into min heap\n");
    InsertHeap(minH, 5);
    InsertHeap(minH, 3);
    InsertHeap(minH, 8);
    InsertHeap(minH, 1);
    InsertHeap(minH, 10);
    
    printf("Min heap after insertion:\n");
    printHeap(minH);
    
    printf("Extracting elements from min heap:\n");
    while (minH->nrElem > 0) {
        printf("%d ", ExtractHeap(minH));
    }
    printf("\n");
    
    // Initialize a max heap
    Heap *maxH = InitHeap(10, maxHeap);
    if (!maxH) {
        printf("Failed to initialize max heap\n");
        freeHeap(&minH);
        return 1;
    }
    
    printf("Inserting elements into max heap\n");
    InsertHeap(maxH, 5);
    InsertHeap(maxH, 3);
    InsertHeap(maxH, 8);
    InsertHeap(maxH, 1);
    InsertHeap(maxH, 10);
    
    printf("Max heap after insertion:\n");
    printHeap(maxH);
    
    printf("Extracting elements from max heap:\n");
    while (maxH->nrElem > 0) {
        printf("%d ", ExtractHeap(maxH));
    }
    printf("\n");
    
    // Clean up
    freeHeap(&minH);
    freeHeap(&maxH);
    
    return 0;
}