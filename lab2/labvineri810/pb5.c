#include <stdio.h>

int progresie(int *v, int st, int dr, int ratie) {
    if (st >= dr) return -1;
    int mij = (st + dr) / 2;

    if ((v[mij] - v[st]) != (mij - st) * ratie)
        if (mij - st == 1) 
            return v[st] + ratie;
    return progresie(v, st, mij, ratie);

    if ((v[dr] - v[mij]) != (dr - mij) * ratie)
        if (dr - mij == 1) 
            return v[mij] + ratie;
    return progresie(v, mij, dr, ratie);
    return -1;
}

int main() {
    int v[100], n;
    scanf("%d", &n);
    for (int i = 0; i < n; i++) 
        scanf("%d", &v[i]);
    int ratie = (v[n - 1] - v[0]) / n;
    printf("%d\n", progresie(v, 0, n - 1, ratie));
    return 0;
}