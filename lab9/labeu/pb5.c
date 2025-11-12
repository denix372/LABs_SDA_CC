#include <stdio.h>
#include <stdlib.h>

typedef struct {
	int n,m;
	int **a;
}graf;

graf initGraph(graf g, int n){
	int i;
	g.n = n;
	g.m = 0;
	g.a = malloc( (n+1)*sizeof(int *));
	for( i = 1; i <= n; i++)
		g.a[i] = calloc(n+1, sizeof(int *));
	return g;
}

graf insertEdge(graf g, int x, int y){
	g.a[x][y] = g.a[y][x] = 1;
	g.m++;
	return g;
}

int getEdge(graf g, int x, int y){
	return g.a[x][y];
}

int bipartit(graf g) {
	int *culori = calloc(g.n + 1, sizeof(int));
	
	for (int start = 1; start <= g.n; start++) { 
		if (culori[start] == 0) { 
			int queue[g.n], front = 0, rear = 0;
			queue[rear++] = start;
			culori[start] = 1; 
			
			while (front < rear) {
				int v = queue[front++];
				
				for (int w = 1; w <= g.n; w++) {
					if (g.a[v][w]) {
						if (culori[w] == 0) { 
							culori[w] = (culori[v] == 1) ? 2 : 1;
							queue[rear++] = w;
						} else if (culori[w] == culori[v]) { 
							free(culori);
							return 0; 
						}
					}
				}
			}
		}
	}
	
	free(culori);
	return 1;
}

int main(){
	int n,i,j,x,y;
	scanf("%d",&n);
	graf g = initGraph(g,n);

	while(scanf("%d%d",&x,&y)==2)
		g = insertEdge(g,x,y);

	if(bipartit(g))
		printf("E bipartit\n");
	else printf("Nu e bipartit\n");

	for (int i = 1; i <= g.n; i++)
		free(g.a[i]);
	free(g.a);

	return 0;
}