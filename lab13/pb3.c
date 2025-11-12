#include <stdio.h>
#include <limits.h>

#define MAX_NODES 100
#define MARE (INT_MAX / 2)

typedef struct {
	int n; 
	int cost[MAX_NODES][MAX_NODES];
} GrafP;

int costEdge(const GrafP *g, int i, int j) {
	if(g->cost[i][j] > 0)
		return g->cost[i][j];
	else return MARE;
}

void dijkstra(const GrafP *g, int p[ ], int d[]) {
	int s[MAX_NODES] = {0};
	int dmin, jmin, i, j;

	for (i = 1; i <= g->n; i++) {
		p[i] = 1;
		d[i] = costEdge(g, 1, i);
	}
	s[1] = 1;

	for (i = 2; i <= g->n; i++) {
		dmin = MARE;
		jmin = -1;

		for (j = 2; j <= g->n; j++) {
			if (!s[j] && d[j] < dmin) {
				dmin = d[j];
				jmin = j;
			}
		}

		if (jmin == -1)
			break;
		s[jmin] = 1;

		for (j = 2; j <= g->n; j++) {
			if (!s[j] && d[j] > d[jmin] + costEdge(g, jmin, j)) {
				d[j] = d[jmin] + costEdge(g, jmin, j);
				p[j] = jmin;
			}
		}
	}
}

void printPath(int p[], int dest) {
	if (dest == 1) {
		printf("%d ", dest);
		return;
	}
	printPath(p, p[dest]);
	printf("-> %d ", dest);
}

int main() {
	GrafP g = {5, {
		{0, 0, 0, 0, 0, 0},
		{0, 0, 5, MARE, 2, 6},
		{0, MARE, 0, 3, MARE, MARE},
		{0, MARE, 4, 0, MARE, 4},
		{0, MARE, 2, 7, 0, 3},
		{0, MARE, MARE, 3, MARE, 0}
	}};
	
	int p[MAX_NODES], d[MAX_NODES];

	dijkstra(&g, p, d);

	printf("Drumul minim de la 1 la fiecare nod:\n");
	for (int i = 2; i <= g.n; i++) {
		printf("Nod %d (Cost %d): ", i, d[i]);
		printPath(p, i);
		printf("\n");
	}

	return 0;
}
