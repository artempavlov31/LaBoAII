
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

void BFS(int** matrix, int N, int start, int* visited) {
    std::queue<int> q;

    q.push(start);
    visited[start] = 1;

    while (!q.empty()) {
        int v = q.front();
        q.pop();

        printf("%d ", v + 1);

        for (int i = 0; i < N; i++) {
            if (matrix[v][i] == 1 && visited[i] == 0) {
                q.push(i);
                visited[i] = 1;
            }
        }
    }
}

void graphTraversal(int** matrix, int N) {
    int* visited = (int*)calloc(N, sizeof(int));

    if (visited == NULL) {
        printf("Ошибка выделения памяти.\n");
        return;
    }

    for (int i = 0; i < N; i++) {
        if (visited[i] == 0) {
            BFS(matrix, N, i, visited);
        }
    }

    free(visited);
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

    printf("Обход графа в ширину:\n");
    graphTraversal(matrix, N);

    printf("\n");

    for (int i = 0; i < N; i++) {
        free(matrix[i]);
    }
    free(matrix);

    return 0;
}