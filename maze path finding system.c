
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

// Adjacency List Node
struct Node {
    int vertex;
    struct Node *next;
};

// Graph
struct Graph {
    struct Node *head[MAX];
};

// Queue for BFS
struct Queue {
    int data[MAX];
    int front;
    int rear;
};

// Global variables
int maze[10][10];
int rows, cols;
struct Graph graph;

// Add edge in graph
void addEdge(int u, int v) {
    struct Node *newNode = malloc(sizeof(struct Node));

    newNode->vertex = v;
    newNode->next = graph.head[u];
    graph.head[u] = newNode;
}

// Create graph from maze
void createGraph() {
    int dr[] = {0, 1};
    int dc[] = {1, 0};

    for (int i = 0; i < rows * cols; i++)
        graph.head[i] = NULL;

    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {

            if (maze[r][c] == 1)
                continue;

            int u = r * cols + c;

            for (int k = 0; k < 2; k++) {
                int nr = r + dr[k];
                int nc = c + dc[k];

                if (nr < rows && nc < cols &&
                        maze[nr][nc] == 0) {

                    int v = nr * cols + nc;

                    addEdge(u, v);
                    addEdge(v, u);
                }
            }
        }
    }
}

// Initialize queue
void initQueue(struct Queue *q) {
    q->front = 0;
    q->rear = -1;
}

// Check empty queue
int isEmpty(struct Queue *q) {
    return q->front > q->rear;
}

// Insert element
void enqueue(struct Queue *q, int value) {
    if (q->rear < MAX - 1)
        q->data[++q->rear] = value;
}

// Delete element
int dequeue(struct Queue *q) {
    return q->data[q->front++];
}

// Print path using parent array
void printPath(int parent[], int end) {
    int path[MAX];
    int count = 0;

    int current = end;

    while (current != -1) {
        path[count++] = current;
        current = parent[current];
    }

    printf("\nPath: ");

    for (int i = count - 1; i >= 0; i--) {
        int r = path[i] / cols;
        int c = path[i] % cols;

        printf("(%d,%d)", r, c);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nTotal Steps: %d\n", count - 1);
}

// BFS Algorithm
void BFS(int start, int end) {
    int visited[MAX] = {0};
    int parent[MAX];

    for (int i = 0; i < MAX; i++)
        parent[i] = -1;

    struct Queue q;
    initQueue(&q);

    visited[start] = 1;
    enqueue(&q, start);

    while (!isEmpty(&q)) {
        int current = dequeue(&q);

        if (current == end) {
            printf("\nBFS: Shortest path found!");
            printPath(parent, end);
            return;
        }

        struct Node *temp = graph.head[current];

        while (temp != NULL) {
            int next = temp->vertex;

            if (!visited[next]) {
                visited[next] = 1;
                parent[next] = current;
                enqueue(&q, next);
            }

            temp = temp->next;
        }
    }

    printf("\nBFS: No path found!\n");
}

// DFS Algorithm
int DFS_Util(int current, int end,
             int visited[], int parent[]) {

    visited[current] = 1;

    if (current == end)
        return 1;

    struct Node *temp = graph.head[current];

    while (temp != NULL) {
        int next = temp->vertex;

        if (!visited[next]) {
            parent[next] = current;

            if (DFS_Util(next, end, visited, parent))
                return 1;
        }

        temp = temp->next;
    }

    return 0;
}

void DFS(int start, int end) {
    int visited[MAX] = {0};
    int parent[MAX];

    for (int i = 0; i < MAX; i++)
        parent[i] = -1;

    if (DFS_Util(start, end, visited, parent)) {
        printf("\nDFS: Path found!");
        printPath(parent, end);
    } else {
        printf("\nDFS: No path found!\n");
    }
}

// Display maze
void displayMaze() {
    printf("\nMaze:\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
}

// Free graph memory
void freeGraph() {
    for (int i = 0; i < rows * cols; i++) {
        struct Node *temp = graph.head[i];

        while (temp != NULL) {
            struct Node *next = temp->next;
            free(temp);
            temp = next;
        }

        graph.head[i] = NULL;
    }
}

// Main function
int main() {
    int sr, sc, er, ec;
    int choice;

    printf("===== MAZE PATH FINDING SYSTEM =====\n");

    printf("\nEnter rows and columns (max 10): ");
    scanf("%d %d", &rows, &cols);

    if (rows < 1 || rows > 10 ||
            cols < 1 || cols > 10) {
        printf("Invalid maze size!\n");
        return 0;
    }

    printf("\nEnter maze (0 = Path, 1 = Wall):\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &maze[i][j]);

            if (maze[i][j] != 0 && maze[i][j] != 1) {
                printf("Invalid maze value!\n");
                return 0;
            }
        }
    }

    displayMaze();

    printf("\nEnter starting position (row col): ");
    scanf("%d %d", &sr, &sc);

    printf("Enter ending position (row col): ");
    scanf("%d %d", &er, &ec);

    if (sr < 0 || sr >= rows ||
            sc < 0 || sc >= cols ||
            er < 0 || er >= rows ||
            ec < 0 || ec >= cols) {
        printf("Invalid coordinates!\n");
        return 0;
    }

    if (maze[sr][sc] == 1 || maze[er][ec] == 1) {
        printf("Start or destination is blocked!\n");
        return 0;
    }

    int start = sr * cols + sc;
    int end = er * cols + ec;

    createGraph();

    do {
        printf("\n===== MENU =====\n");
        printf("1. Find Path using BFS\n");
        printf("2. Find Path using DFS\n");
        printf("3. Find Path using Both\n");
        printf("4. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            BFS(start, end);
            break;

        case 2:
            DFS(start, end);
            break;

        case 3:
            BFS(start, end);
            DFS(start, end);
            break;

        case 4:
            printf("\nThank you for using the system!\n");
            break;

        default:
            printf("\nInvalid choice!\n");
        }

    } while (choice != 4);

    freeGraph();

    return 0;
}
