#include <stdio.h>

void merge(int v[], int st, int mij, int dr) {
    int n1 = mij - st + 1;
    int n2 = dr - mij;
    int left[n1], right[n2];

    for (int i = 0; i < n1; i++) 
        left[i] = v[st + i];
    for (int i = 0; i < n2; i++) 
        right[i] = v[mij + i + 1];

    int i = 0, j = 0, k = st;
    while (i < n1 && j < n2) {
        if (left[i] <= right[j])
            v[k++] = left[i++];
        else
            v[k++] = right[j++];
    }

    while (i < n1) v[k++] = left[i++];
    while (j < n2) v[k++] = right[j++];
}

void mergeSort(int v[], int st, int dr) {
    if (st < dr) {
        int mij = st + (dr - st) / 2;

        mergeSort(v, st, mij);
        mergeSort(v, mij + 1, dr);
        merge(v, st, mij, dr);
    }
}

int main() {
    int n, v[100];
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &v[i]);
    mergeSort(v, 0, n - 1);

    for (int i = 0; i < n; i++) printf("%d ", v[i]);
    printf("\n");
    return 0;
}