#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int n, m;
    int **a;
} Graf;


Graf initGraph(Graf g, int n) {
    int i;
    g.n = n;
    g.m = 0;
    g.a = (int**) malloc((n + 1) * sizeof(int*));
    for (i = 1; i <= n; i++) {
        g.a[i] = (int*) calloc((n + 1), sizeof(int));
    }
    return g;
}


void computeDegrees(Graf g) {
    int i, j, degree;
    for (i = 1; i <= g.n; i++) {
        degree = 0;
        for (j = 1; j <= g.n; j++) {
            if (g.a[i][j] == 1) {
                degree++;
            }
        }
        printf("Gradul nodului %d: %d\n", i, degree);
    }
}

int main() {
    Graf g;
    int n = 5;
    g = initGraph(g, n);
    
    g.a[1][2] = 1;
    g.a[2][3] = 1;
    g.a[3][4] = 1;
    g.a[4][5] = 1;

    computeDegrees(g);

    for (int i = 1; i <= n; i++) {
        free(g.a[i]);
    }
    free(g.a);

    return 0;
}
