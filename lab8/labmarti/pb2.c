#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct HuffNode {
    char ch;
    int freq;
    struct HuffNode *left, *right;
} HuffNode;

typedef struct MinHeap {
    int size;
    int capacity;
    HuffNode **array;
} MinHeap;

HuffNode* createNode(char ch, int freq) {
    HuffNode *node = (HuffNode*)malloc(sizeof(HuffNode));
    node->ch = ch;
    node->freq = freq;
    node->left = node->right = NULL;
    return node;
}

MinHeap* createMinHeap(int capacity) {
    MinHeap *heap = (MinHeap*)malloc(sizeof(MinHeap));
    heap->size = 0;
    heap->capacity = capacity;
    heap->array = (HuffNode**)malloc(capacity * sizeof(HuffNode*));
    return heap;
}

void swapNodes(HuffNode **a, HuffNode **b) {
    HuffNode *temp = *a;
    *a = *b;
    *b = temp;
}

void heapify(MinHeap *heap, int idx) {
    int smallest = idx;
    int left = 2 * idx + 1;
    int right = 2 * idx + 2;

    if (left < heap->size && heap->array[left]->freq < heap->array[smallest]->freq)
        smallest = left;
    if (right < heap->size && heap->array[right]->freq < heap->array[smallest]->freq)
        smallest = right;

    if (smallest != idx) {
        swapNodes(&heap->array[idx], &heap->array[smallest]);
        heapify(heap, smallest);
    }
}

HuffNode* extractMin(MinHeap *heap) {
    HuffNode *temp = heap->array[0];
    heap->array[0] = heap->array[heap->size - 1];
    heap->size--;
    heapify(heap, 0);
    return temp;
}

void insertMinHeap(MinHeap *heap, HuffNode *node) {
    heap->size++;
    int i = heap->size - 1;

    while (i > 0 && node->freq < heap->array[(i - 1) / 2]->freq) {
        heap->array[i] = heap->array[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    heap->array[i] = node;
}

MinHeap* buildMinHeap(char chars[], int freq[], int n) {
    MinHeap *heap = createMinHeap(n);
    for (int i = 0; i < n; i++)
        heap->array[i] = createNode(chars[i], freq[i]);

    heap->size = n;
    for (int i = (heap->size - 2) / 2; i >= 0; i--)
        heapify(heap, i);

    return heap;
}

HuffNode* buildHuffmanTree(char chars[], int freq[], int n) {
    MinHeap *heap = buildMinHeap(chars, freq, n);

    while (heap->size > 1) {
        HuffNode *left = extractMin(heap);
        HuffNode *right = extractMin(heap);
        HuffNode *top = createNode('$', left->freq + right->freq);
        top->left = left;
        top->right = right;
        insertMinHeap(heap, top);
    }
    return extractMin(heap);
}

void printCodes(HuffNode *root, char *code, int idx) {
    if (!root)
        return;

    if (root->left) {
        code[idx] = '0';
        printCodes(root->left, code, idx + 1);
    }
    if (root->right) {
        code[idx] = '1';
        printCodes(root->right, code, idx + 1);
    }
    if (!root->left && !root->right) {
        code[idx] = '\0';
        printf("%c: %s\n", root->ch, code);
    }
}

int main() {
    FILE *file = fopen("huff.in", "r");
    if (!file) {
        printf("Eroare la deschiderea fișierului.\n");
        return 1;
    }

    int n;
    fscanf(file, "%d", &n);

    char chars[n];
    int freq[n];
    for (int i = 0; i < n; i++)
        fscanf(file, " %c %d", &chars[i], &freq[i]);

    fclose(file);

    HuffNode *root = buildHuffmanTree(chars, freq, n);
    char code[100];
    printCodes(root, code, 0);

    return 0;
}
