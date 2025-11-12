#include <stdio.h>

void swap(int *a, int *b) {
    int aux = *a;
    *a = *b;
    *b = aux;
}

int partition(int *v, int st, int dr) {
    int pivot = v[dr];
    int i = st;
    for (int j = st; j < dr; j++) 
        if (v[j] < pivot) { 
            swap(&v[i], &v[j]);
            i++;
        }
    swap(&v[i], &v[dr]); 
    return i;
}

int quickSelect(int *v, int st, int dr, int k) {
    if (st <= dr) {
        int poz = partition(v, st, dr);
        if (poz == k) return v[poz];
        else if (poz > k)
            return quickSelect(v, st, poz - 1, k);
        else
            return quickSelect(v, poz + 1, dr, k);
    }
    return -1; // Eroare dacă nu găsește
}

int main() {
    int n, k, v[100];
    scanf("%d%d", &n, &k);
    for (int i = 0; i < n; i++) 
        scanf("%d", &v[i]);
    printf("Elementul al %d-lea cel mai mic din șir este %d\n", k, quickSelect(v, 0, n - 1, k - 1));
    return 0;
}

