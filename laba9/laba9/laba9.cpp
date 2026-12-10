#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <queue>

void generateMatrix(int** matrix, int N) {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            matrix[i][j] = rand() % 2;
            matrix[j][i] = matrix[i][j];
        }
        matrix[i][i] = 0;
    }
}

void BFSD(int** matrix, int N, int start, int* dist) {
    std::queue<int> q;

    q.push(start);
    dist[start] = 0;

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        for (int i = 0; i < N; i++) {
            if (matrix[v][i] == 1 && dist[i] == -1) {
                q.push(i);
                dist[i] = dist[v] + 1;
            }
        }
    }
}

void graphDistances(int** matrix, int N, int start_point) {
    int* dist = (int*)malloc(N * sizeof(int));

    if (dist == NULL) {
        printf("Ошибка выделения памяти.\n");
        return;
    }

    for (int i = 0; i < N; i++) {
        dist[i] = -1;
    }

    BFSD(matrix, N, start_point - 1, dist);

    printf("Расстояния от вершины %d:\n", start_point);

    for (int i = 0; i < N; i++) {
        printf("До вершины %d: %d\n", i + 1, dist[i]);
    }

    free(dist);
}

int main() {
    srand((unsigned int)time(NULL));
    setlocale(LC_ALL, ".UTF8");

    int N;

    printf("Введите количество вершин графа: ");
    scanf("%d", &N);

    if (N < 1) {
        printf("Ошибка: количество вершин должно быть положительным.\n");
        return 1;
    }

    int** matrix = (int**)malloc(N * sizeof(int*));

    if (matrix == NULL) {
        printf("Ошибка выделения памяти.\n");
        return 1;
    }

    for (int i = 0; i < N; i++) {
        matrix[i] = (int*)malloc(N * sizeof(int));

        if (matrix[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(matrix[j]);
            }
            free(matrix);
            return 1;
        }
    }

    generateMatrix(matrix, N);

    printf("Матрица смежности графа:\n");

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    int start_point;
    printf("Введите начальную вершину (от 1 до %d): ", N);
    scanf("%d", &start_point);

    if (start_point < 1 || start_point > N) {
        printf("Ошибка: вершина должна быть в диапазоне от 1 до %d.\n", N);
        for (int i = 0; i < N; i++) {
            free(matrix[i]);
        }
        free(matrix);
        return 1;
    }

    graphDistances(matrix, N, start_point);

    for (int i = 0; i < N; i++) {
        free(matrix[i]);
    }
    free(matrix);

    return 0;
}
