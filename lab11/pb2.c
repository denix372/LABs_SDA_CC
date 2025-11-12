#include <stdio.h>
#include <limits.h>

#define MAX_NODES 100
#define MARE (INT_MAX / 2)

void floyd(int n, int A[MAX_NODES][MAX_NODES]) {
	int i, j, k;

	for (i = 0; i < n; i++) {
		for (j = 0; j < n; j++) {
			if (i == j) {
				A[i][j] = 0;
			} else if (A[i][j] == 0) {
				A[i][j] = MARE;
			}
		}
	}

	for (k = 0; k < n; k++) {
		for (i = 0; i < n; i++) {
			for (j = 0; j < n; j++) {
				if (A[i][k] + A[k][j] < A[i][j]) {
					A[i][j] = A[i][k] + A[k][j];
				}
			}
		}
	}
}

void printMatrix(int n, int A[MAX_NODES][MAX_NODES]) {
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if (A[i][j] == MARE) {
				printf("INF ");
			} else {
				printf("%3d ", A[i][j]);
			}
		}
		printf("\n");
	}
}

int main() {
	int n = 5;
	int A[MAX_NODES][MAX_NODES] = {
		{0, 3, 0, 7, 0},
		{3, 0, 4, 0, 8},
		{0, 4, 0, 1, 0},
		{7, 0, 1, 0, 2},
		{0, 8, 0, 2, 0}
	};

	floyd(n, A);

	printf("Matricea distanțelor minime:\n");
	printMatrix(n, A);

	return 0;
}
