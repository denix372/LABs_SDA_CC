#include <stdio.h>

int count(int *v, int st, int mij, int dr) {
    int n1 = mij - st + 1, n2 = dr - mij;
    int left[n1], right[n2];

    for (int i = 0; i < n1; i++) 
        left[i] = v[st + i];
    for (int i = 0; i < n2; i++) 
        right[i] = v[mij + 1 + i];
    int i = 0, j = 0, k = st, inv = 0;

    while (i < n1 && j < n2) {
        if (left[i] <= right[j])
            v[k++] = left[i++];
        else {
            v[k++] = right[j++];
            inv += n1 - i;
        }
    }

    while (i < n1) v[k++] = left[i++];
    while (j < n2) v[k++] = right[j++];

    return inv;
}

int mergeSortandCount(int *v, int st, int dr) {
    int inv = 0;
    if (st < dr) {
        int mij = (st + dr) / 2;
        inv += mergeSortandCount(v, st, mij);
        inv += mergeSortandCount(v, mij + 1, dr);
        inv += count(v, st, mij, dr);
    }
    return inv;
}

int main() {
    int n, v[100];
    scanf("%d", &n);
    for (int i = 0; i < n; i++) 
        scanf("%d", &v[i]);
    printf("%d\n", mergeSortandCount(v, 0, n - 1));
    return 0;
}
