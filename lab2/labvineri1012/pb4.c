#include <limits.h>
#include <stdio.h>

int sumaMaxMij(int *v, int st, int mij, int dr) {
    int suma_st = INT_MIN, suma_dr = INT_MIN, suma = 0;
    for (int i = mij; i >= st; i--) {
        suma += v[i];
        if (suma > suma_st) suma_st = suma;
    }

    suma = 0;
    for (int i = mij + 1; i <= dr; i++) {
        suma += v[i];
        if (suma > suma_dr) suma_dr = suma;
    }
    return suma_dr + suma_st;
}

int maxSum(int *v, int st, int dr) {
    if (st == dr) return v[st];
    int mij = (st + dr) / 2;
    int max_st = maxSum(v, st, mij);
    int max_dr = maxSum(v, mij + 1, dr);
    int max_mij = sumaMaxMij(v, st, mij, dr);

    if (max_st >= max_dr && max_st >= max_mij)
        return max_st;
    else if (max_dr >= max_st && max_dr >= max_mij)
        return max_dr;
    else
        return max_mij;
}

int main() {
    int n, v[100];
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &v[i]);
    printf("%d\n", maxSum(v, 0, n - 1));
    return 0;
}
