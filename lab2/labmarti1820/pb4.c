#include <stdio.h>

int firstoc(int *v, int st, int dr, int x) {
    if (st <= dr) {
        int mij = (st + dr) / 2;
        if ((mij == 0 || x > v[mij - 1]) && v[mij] == x)
            return mij;
        else if (x > v[mij])
            return firstoc(v, mij + 1, dr, x);
        else
            return firstoc(v, st, mij - 1, x);
    }
    return -1;
}

int lastoc(int *v, int st, int dr, int x) {
    if (st <= dr) {
        int mij = (st + dr) / 2;
        if ((mij == dr || x < v[mij + 1]) && v[mij] == x)
            return mij;
        else if (x < v[mij])
            return lastoc(v, st, mij - 1, x);
        else
            return lastoc(v, mij + 1, dr, x);
    }
    return -1;
}

int doublebsearch(int n, int *v, int x) {
    int fo = firstoc(v, 0, n - 1, x);
    if (fo == -1) return 0;
    int lo = lastoc(v, 0, n - 1, x);
    return lo - fo + 1;
}

int main() {
    int n, v[100], x;
    scanf("%d%d", &n, &x);
    for (int i = 0; i < n; i++) scanf("%d", &v[i]);
    printf("%d\n", doublebsearch(n, v, x));
}