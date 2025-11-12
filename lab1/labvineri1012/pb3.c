#include <stdio.h>

// Funcția pentru calcularea sumelor parțiale
int sum(int *v, int st, int dr)
{
    int s = 0;
    for (int i = st; i <= dr; i++)
        s += v[i];
    return s;
}

// Funcția recursivă pentru găsirea punctului de echilibru
int echi(int *v, int st, int dr)
{
    if (st > dr)
        return -1;

    if (st == dr)
        return st;

    int mij = (st + dr) / 2;

    int sum_st = sum(v, st, mij - 1);
    int sum_dr = sum(v, mij + 1, dr);

    if (sum_st == sum_dr)
        return mij;

    if (sum_st > sum_dr)
        return echi(v, st, mij - 1);
    else
        return echi(v, mij + 1, dr);
}

int main()
{
    int n, v[100];
    scanf("%d", &n);
    for (int i = 0; i < n; i++)
        scanf("%d", &v[i]);

    int result = echi(v, 0, n - 1);
    if (result != -1)
        printf("Punctul de echilibru este la indexul %d\n", result);
    else
        printf("Nu există un punct de echilibru în array.\n");

    return 0;
}
