
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIZE 9
#define MAX 362880

int goal[SIZE] = {1, 2, 3, 4, 5, 6, 7, 8, 0};

typedef struct {
    int state[SIZE];
    int path[100][SIZE];
    int path_len;
} Node;

Node queue[MAX];

int front = 0, rear = 0;

int visited[MAX][SIZE];
int visited_count = 0;

int isVisited(int state[]) {
    for (int i = 0; i < visited_count; i++) {
        if (memcmp(visited[i], state, sizeof(int) * SIZE) == 0)
            return 1;
    }
    return 0;
}

void addVisited(int state[]) {
    memcpy(visited[visited_count++], state, sizeof(int) * SIZE);
}

int isGoal(int state[]) {
    return memcmp(state, goal, sizeof(int) * SIZE) == 0;
}

void bfs(int start[]) {

    Node initial;

    memcpy(initial.state, start, sizeof(int) * SIZE);

    memcpy(initial.path[0], start, sizeof(int) * SIZE);

    initial.path_len = 1;

    queue[rear++] = initial;

    addVisited(start);

    int moves[] = {-3, 3, -1, 1};

    while (front < rear) {

        Node current = queue[front++];

        if (isGoal(current.state)) {

            printf("Solution Found:\n\n");

            for (int i = 0; i < current.path_len; i++) {

                for (int j = 0; j < SIZE; j++) {

                    printf("%d ", current.path[i][j]);

                    if (j % 3 == 2)
                        printf("\n");
                }

                printf("\n");
            }

            return;
        }

        int zero = 0;

        for (int i = 0; i < SIZE; i++) {
            if (current.state[i] == 0) {
                zero = i;
                break;
            }
        }

        for (int i = 0; i < 4; i++) {

            int new_pos = zero + moves[i];

            if (new_pos < 0 || new_pos >= SIZE)
                continue;

            if (moves[i] == -1 && zero % 3 == 0)
                continue;

            if (moves[i] == 1 && zero % 3 == 2)
                continue;

            int new_state[SIZE];

            memcpy(new_state, current.state, sizeof(int) * SIZE);

            int temp = new_state[zero];
            new_state[zero] = new_state[new_pos];
            new_state[new_pos] = temp;

            if (!isVisited(new_state)) {

                addVisited(new_state);

                Node next;

                memcpy(next.state, new_state, sizeof(int) * SIZE);

                memcpy(next.path, current.path,
                       sizeof(int) * SIZE * current.path_len);

                memcpy(next.path[current.path_len], new_state,
                       sizeof(int) * SIZE);

                next.path_len = current.path_len + 1;

                queue[rear++] = next;
            }
        }
    }

    printf("No solution\n");
}

int main() {

    int start[SIZE] = {
        1, 2, 3,
        4, 0, 6,
        7, 5, 8
    };

    bfs(start);

    return 0;
}
