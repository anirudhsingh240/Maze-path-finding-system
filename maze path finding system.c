
#include <stdio.h>

#define N 10

int maze[N][N], rows, cols;
int visited[N][N], parent[N][N];

int dr[] = {0, 1, 0, -1};
int dc[] = {1, 0, -1, 0};

// Print path and return total steps
int printPath(int r, int c) {
    int steps = 0;

    if (parent[r][c] != -1) {
        int p = parent[r][c];
        steps = printPath(p / cols, p % cols) + 1;
        printf(" -> ");
    }

    printf("(%d,%d)", r, c);
    return steps;
}

// Reset visited and parent arrays
void reset() {
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++) {
            visited[i][j] = 0;
            parent[i][j] = -1;
        }
}

// BFS - Shortest Path
void BFS(int sr, int sc, int er, int ec) {
    int q[N * N][2], front = 0, rear = 0;

    reset();

    q[rear][0] = sr;
    q[rear++][1] = sc;
    visited[sr][sc] = 1;

    while (front < rear) {
        int r = q[front][0];
        int c = q[front++][1];

        if (r == er && c == ec) {
            printf("\nBFS: Shortest Path Found\nPath: ");
            int steps = printPath(er, ec);
            printf("\nTotal Steps: %d\n", steps);
            return;
        }

        for (int k = 0; k < 4; k++) {
            int nr = r + dr[k];
            int nc = c + dc[k];

            if (nr >= 0 && nr < rows &&
                nc >= 0 && nc < cols &&
                maze[nr][nc] == 0 && !visited[nr][nc]) {

                visited[nr][nc] = 1;
                parent[nr][nc] = r * cols + c;

                q[rear][0] = nr;
                q[rear++][1] = nc;
            }
        }
    }

    printf("\nBFS: No Path Found!\n");
}

// DFS - Recursive Search
int DFS(int r, int c, int er, int ec) {
    visited[r][c] = 1;

    if (r == er && c == ec)
        return 1;

    for (int k = 0; k < 4; k++) {
        int nr = r + dr[k];
        int nc = c + dc[k];

        if (nr >= 0 && nr < rows &&
            nc >= 0 && nc < cols &&
            maze[nr][nc] == 0 && !visited[nr][nc]) {

            parent[nr][nc] = r * cols + c;

            if (DFS(nr, nc, er, ec))
                return 1;
        }
    }

    return 0;
}

// Run DFS
void runDFS(int sr, int sc, int er, int ec) {
    reset();

    if (DFS(sr, sc, er, ec)) {
        printf("\nDFS: Path Found\nPath: ");
        int steps = printPath(er, ec);
        printf("\nTotal Steps: %d\n", steps);
    } else {
        printf("\nDFS: No Path Found!\n");
    }
}

// Main Function
int main() {
    int sr, sc, er, ec, choice;

    printf("===== MAZE PATH FINDING SYSTEM =====\n");

    printf("Enter rows and columns: ");
    if (scanf("%d%d", &rows, &cols) != 2 ||
        rows < 1 || rows > N || cols < 1 || cols > N) {
        printf("Invalid maze size!\n");
        return 0;
    }

    printf("Enter maze (0=Path, 1=Wall):\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (scanf("%d", &maze[i][j]) != 1 ||
                (maze[i][j] != 0 && maze[i][j] != 1)) {
                printf("Invalid maze value!\n");
                return 0;
            }
        }
    }

    printf("\nMaze:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            printf("%d ", maze[i][j]);
        printf("\n");
    }

    printf("Enter start position (row col): ");
    if (scanf("%d%d", &sr, &sc) != 2) {
        printf("Invalid input!\n");
        return 0;
    }

    printf("Enter end position (row col): ");
    if (scanf("%d%d", &er, &ec) != 2) {
        printf("Invalid input!\n");
        return 0;
    }

    if (sr < 0 || sr >= rows || sc < 0 || sc >= cols ||
        er < 0 || er >= rows || ec < 0 || ec >= cols ||
        maze[sr][sc] == 1 || maze[er][ec] == 1) {
        printf("Invalid or blocked position!\n");
        return 0;
    }

    do {
        printf("\n===== MENU =====\n");
        printf("1. BFS\n2. DFS\n3. Both\n4. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1)
            return 0;

        switch (choice) {
            case 1:
                BFS(sr, sc, er, ec);
                break;

            case 2:
                runDFS(sr, sc, er, ec);
                break;

            case 3:
                BFS(sr, sc, er, ec);
                runDFS(sr, sc, er, ec);
                break;

            case 4:
                printf("Thank you!\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

    } while (choice != 4);

    return 0;
}
