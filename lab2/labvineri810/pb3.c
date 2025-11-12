#include <stdio.h>
int verifdub(int *v, int st, int dr, int *dup) {
    for (int i = st; i < dr; i++)
        for (int j = i + 1; j <= dr; j++)
            if (v[i] == v[j]) {
                *dup = v[i];
                return 1;
            }
    return 0;
}

int dub(int *v, int st, int dr, int *dup) {
    if (st >= dr) return 0;
    int mij = (st + dr) / 2;
    if (dub(v, st, mij, dup)) return 1;
    if (dub(v, mij + 1, dr, dup)) return 1;
    if (verifdub(v, st, dr, dup)) return 1;
    return 0;
}

int main() {
    int n, v[100];
    scanf("%d", &n);
    for (int i = 0; i < n; i++) scanf("%d", &v[i]);
    int dup;
    if (dub(v, 0, n - 1, &dup))
        printf("Are duplicate %d\n", dup);
    else
        printf("NU are duplicate\n");
    return 0;
}
