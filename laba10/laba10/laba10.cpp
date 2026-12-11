
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <queue>

void generateUndirectedMatrix(int** matrix, int N) {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            matrix[i][j] = rand() % 2;
            matrix[j][i] = matrix[i][j];
        }
        matrix[i][i] = 0;
    }
}

void generateDirectedMatrix(int** matrix, int N) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j) {
                matrix[i][j] = 0;
            }
            else {
                matrix[i][j] = rand() % 2;
            }
        }
    }
}

void generateWeightedDirectedMatrix(int** matrix, int N) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j) {
                matrix[i][j] = 0;
            }
            else {
                matrix[i][j] = rand() % 11;
            }
        }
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
            if (matrix[v][i] > 0 && dist[i] == -1) {
                q.push(i);
                dist[i] = dist[v] + matrix[v][i];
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

void graphRadiusAndDiameter(int** matrix, int N) {
    int* dist = (int*)malloc(N * sizeof(int));
    int* eccentricities = (int*)malloc(N * sizeof(int));

    if (dist == NULL || eccentricities == NULL) {
        printf("Ошибка выделения памяти.\n");
        free(dist);
        free(eccentricities);
        return;
    }

    int radius = -1;
    int diameter = 0;

    for (int start = 0; start < N; start++) {
        for (int i = 0; i < N; i++) {
            dist[i] = -1;
        }

        BFSD(matrix, N, start, dist);

        int eccentricity = 0;

        for (int i = 0; i < N; i++) {
            if (dist[i] == -1) {
                printf("Граф несвязный или не является сильно связным.\n");
                printf("Радиус и диаметр не определены.\n");

                free(dist);
                free(eccentricities);
                return;
            }

            if (dist[i] > eccentricity) {
                eccentricity = dist[i];
            }
        }

        eccentricities[start] = eccentricity;

        printf("Эксцентриситет вершины %d: %d\n",
            start + 1, eccentricity);

        if (radius == -1 || eccentricity < radius) {
            radius = eccentricity;
        }

        if (eccentricity > diameter) {
            diameter = eccentricity;
        }
    }

    printf("Радиус графа: %d\n", radius);
    printf("Диаметр графа: %d\n", diameter);

    printf("Центральные вершины: ");
    for (int i = 0; i < N; i++) {
        if (eccentricities[i] == radius) {
            printf("%d ", i + 1);
        }
    }

    printf("\nПериферийные вершины: ");
    for (int i = 0; i < N; i++) {
        if (eccentricities[i] == diameter) {
            printf("%d ", i + 1);
        }
    }

    printf("\n");

    free(dist);
    free(eccentricities);
}

int main() {
    srand((unsigned int)time(NULL));
    setlocale(LC_ALL, ".UTF8");

    int N1, N2, N3;
    int start_point;

    printf("Введите количество вершин неориентированного графа: ");
    scanf("%d", &N1);

    if (N1 < 1) {
        printf("Ошибка: количество вершин должно быть положительным.\n");
        return 1;
    }

    int** matrix = (int**)malloc(N1 * sizeof(int*));

    if (matrix == NULL) {
        printf("Ошибка выделения памяти.\n");
        return 1;
    }

    for (int i = 0; i < N1; i++) {
        matrix[i] = (int*)malloc(N1 * sizeof(int));

        if (matrix[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(matrix[j]);
            }
            free(matrix);
            return 1;
        }
    }

    generateUndirectedMatrix(matrix, N1);

    printf("\nМатрица смежности неориентированного графа:\n");

    for (int i = 0; i < N1; i++) {
        for (int j = 0; j < N1; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    printf("Введите начальную вершину (от 1 до %d): ", N1);
    scanf("%d", &start_point);

    if (start_point < 1 || start_point > N1) {
        printf("Ошибка: неверная начальная вершина.\n");
        for (int i = 0; i < N1; i++) {
            free(matrix[i]);
        }
        free(matrix);
        return 1;
    }

    printf("\nПоиск расстояния в неориентированном графе:\n");
    graphDistances(matrix, N1, start_point);

    printf("\nРасчет радиуса и диаметра неориентированного графа:\n");
    graphRadiusAndDiameter(matrix, N1);

    printf("\nВведите количество вершин ориентированного графа: ");
    scanf("%d", &N2);

    if (N2 < 1) {
        printf("Ошибка: количество вершин должно быть положительным.\n");
        for (int i = 0; i < N1; i++) {
            free(matrix[i]);
        }
        free(matrix);
        return 1;
    }

    int** matrix2 = (int**)malloc(N2 * sizeof(int*));

    if (matrix2 == NULL) {
        printf("Ошибка выделения памяти.\n");
        for (int i = 0; i < N1; i++) {
            free(matrix[i]);
        }
        free(matrix);
        return 1;
    }

    for (int i = 0; i < N2; i++) {
        matrix2[i] = (int*)malloc(N2 * sizeof(int));

        if (matrix2[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(matrix2[j]);
            }
            free(matrix2);

            for (int j = 0; j < N1; j++) {
                free(matrix[j]);
            }
            free(matrix);
            return 1;
        }
    }

    generateDirectedMatrix(matrix2, N2);

    printf("\nМатрица смежности ориентированного графа:\n");

    for (int i = 0; i < N2; i++) {
        for (int j = 0; j < N2; j++) {
            printf("%d ", matrix2[i][j]);
        }
        printf("\n");
    }

    printf("Введите начальную вершину (от 1 до %d): ", N2);
    scanf("%d", &start_point);

    if (start_point < 1 || start_point > N2) {
        printf("Ошибка: неверная начальная вершина.\n");

        for (int i = 0; i < N1; i++) {
            free(matrix[i]);
        }
        free(matrix);

        for (int i = 0; i < N2; i++) {
            free(matrix2[i]);
        }
        free(matrix2);

        return 1;
    }

    printf("\nПоиск расстояния в ориентированном графе:\n");
    graphDistances(matrix2, N2, start_point);

    printf("\nРасчет радиуса и диаметра ориентированного графа:\n");
    graphRadiusAndDiameter(matrix2, N2);

    printf("\nВведите количество вершин ориентированного взвешенного графа: ");
    scanf("%d", &N3);

    if (N3 < 1) {
        printf("Ошибка: количество вершин должно быть положительным.\n");

        for (int i = 0; i < N1; i++) {
            free(matrix[i]);
        }
        free(matrix);

        for (int i = 0; i < N2; i++) {
            free(matrix2[i]);
        }
        free(matrix2);

        return 1;
    }

    int** matrix3 = (int**)malloc(N3 * sizeof(int*));

    if (matrix3 == NULL) {
        printf("Ошибка выделения памяти.\n");

        for (int i = 0; i < N1; i++) {
            free(matrix[i]);
        }
        free(matrix);

        for (int i = 0; i < N2; i++) {
            free(matrix2[i]);
        }
        free(matrix2);

        return 1;
    }

    for (int i = 0; i < N3; i++) {
        matrix3[i] = (int*)malloc(N3 * sizeof(int));

        if (matrix3[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(matrix3[j]);
            }
            free(matrix3);

            for (int j = 0; j < N1; j++) {
                free(matrix[j]);
            }
            free(matrix);

            for (int j = 0; j < N2; j++) {
                free(matrix2[j]);
            }
            free(matrix2);

            return 1;
        }
    }

    generateWeightedDirectedMatrix(matrix3, N3);

    printf("\nМатрица смежности ориентированного взвешенного графа:\n");

    for (int i = 0; i < N3; i++) {
        for (int j = 0; j < N3; j++) {
            printf("%d ", matrix3[i][j]);
        }
        printf("\n");
    }

    printf("Введите начальную вершину (от 1 до %d): ", N3);
    scanf("%d", &start_point);

    if (start_point < 1 || start_point > N3) {
        printf("Ошибка: неверная начальная вершина.\n");

        for (int i = 0; i < N1; i++) {
            free(matrix[i]);
        }
        free(matrix);

        for (int i = 0; i < N2; i++) {
            free(matrix2[i]);
        }
        free(matrix2);

        for (int i = 0; i < N3; i++) {
            free(matrix3[i]);
        }
        free(matrix3);

        return 1;
    }

    printf("\nПоиск расстояния в ориентированном взвешенном графе:\n");
    graphDistances(matrix3, N3, start_point);

    for (int i = 0; i < N1; i++) {
        free(matrix[i]);
    }
    free(matrix);

    for (int i = 0; i < N2; i++) {
        free(matrix2[i]);
    }
    free(matrix2);

    for (int i = 0; i < N3; i++) {
        free(matrix3[i]);
    }
    free(matrix3);

    return 0;
}
