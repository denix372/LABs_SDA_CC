#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int row, col;
} Pair;

typedef struct {
    Pair *data;
    int front, rear, size, capacity;
} Queue;

Queue *createQueue(int capacity) {
    Queue *queue = (Queue *)malloc(sizeof(Queue));
    queue->capacity = capacity;
    queue->front = 0;
    queue->size = 0;
    queue->rear = capacity - 1;
    queue->data = (Pair *)malloc(capacity * sizeof(Pair));
    return queue;
}

int isEmpty(Queue *queue) {
    return queue->size == 0;
}

void enqueue(Queue *queue, int row, int col) {
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->data[queue->rear].row = row;
    queue->data[queue->rear].col = col;
    queue->size++;
}

Pair dequeue(Queue *queue) {
    Pair item = queue->data[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;
    return item;
}

void freeQueue(Queue *queue) {
    free(queue->data);
    free(queue);
}

int spreadVirus(int **grid, int n, int m) {
    int directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    Queue *queue = createQueue(n * m);
    int healthyCount = 0;

    // Adaugăm toate celulele infectate (1) în coadă și numărăm celulele sănătoase (0)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (grid[i][j] == 1) {
                enqueue(queue, i, j);
            } else if (grid[i][j] == 0) {
                healthyCount++;
            }
        }
    }

    if (healthyCount == 0) {
        freeQueue(queue);
        return 0; // Toate celulele sunt deja infectate
    }

    int time = 0;
    while (!isEmpty(queue)) {
        int levelSize = queue->size; 

        for (int i = 0; i < levelSize; i++) {
            Pair current = dequeue(queue);

            for (int d = 0; d < 4; d++) {
                int newRow = current.row + directions[d][0];
                int newCol = current.col + directions[d][1];

                if (newRow >= 0 && newRow < n && newCol >= 0 && newCol < m && grid[newRow][newCol] == 0) {
                    grid[newRow][newCol] = 1; 
                    enqueue(queue, newRow, newCol);
                    healthyCount--;

                    if (healthyCount == 0) {
                        freeQueue(queue);
                        return time + 1;
                    }
                }
            }
        }
        time++;
    }

    freeQueue(queue);
    return -1;
}

int main() {
    int n, m;
    printf("Introduceți dimensiunile matricei (n m): ");
    scanf("%d %d", &n, &m);

    int **grid = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        grid[i] = (int *)malloc(m * sizeof(int));
    }

    printf("Introduceți matricea (%dx%d):\n", n, m);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            scanf("%d", &grid[i][j]);
        }
    }

    int result = spreadVirus(grid, n, m);
    if (result == -1) {
        printf("Nu toate celulele pot fi infectate.\n");
    } else {
        printf("Toate celulele se infectează în %d unități de timp.\n", result);
    }

    for (int i = 0; i < n; i++) {
        free(grid[i]);
    }
    free(grid);

    return 0;
}
