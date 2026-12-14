#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <string.h>
#include <queue>
#include <utility>
#include <chrono>

int waveAlgorithm(int** maze, int rows, int cols,
                  int startRow, int startCol,
                  int finishRow, int finishCol,
                  int* pathLength) {

    int** distance = (int**)malloc(rows * sizeof(int*));

    if (distance == NULL) {
        return -1;
    }

    int allocationError = 0;

    for (int i = 0; i < rows; i++) {
        distance[i] = (int*)malloc(cols * sizeof(int));

        if (distance[i] == NULL) {
            allocationError = 1;

            for (int j = 0; j < i; j++) {
                free(distance[j]);
            }

            free(distance);
            return -1;
        }
    }

    
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            distance[i][j] = -1;
        }
    }

   
    std::queue<std::pair<int, int>> q;

    distance[startRow][startCol] = 0;
    q.push({startRow, startCol});

    
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    while (!q.empty()) {

        int currentRow = q.front().first;
        int currentCol = q.front().second;

        q.pop();

        if (currentRow == finishRow && currentCol == finishCol) {
            break;
        }

        for (int i = 0; i < 4; i++) {

            int newRow = currentRow + dx[i];
            int newCol = currentCol + dy[i];

           
            if (newRow < 0 || newRow >= rows ||
                newCol < 0 || newCol >= cols) {
                continue;
            }

           
            if (maze[newRow][newCol] == 0 &&
                distance[newRow][newCol] == -1) {

                distance[newRow][newCol] =
                    distance[currentRow][currentCol] + 1;

                q.push({newRow, newCol});
            }
        }
    }

    
    if (distance[finishRow][finishCol] == -1) {

        *pathLength = -1;

        for (int i = 0; i < rows; i++) {
            free(distance[i]);
        }

        free(distance);

        return 0;
    }

   
    *pathLength = distance[finishRow][finishCol];

   
    int currentRow = finishRow;
    int currentCol = finishCol;

    while (currentRow != startRow || currentCol != startCol) {

        maze[currentRow][currentCol] = 2;

        int previousDistance = distance[currentRow][currentCol] - 1;

        for (int i = 0; i < 4; i++) {

            int newRow = currentRow + dx[i];
            int newCol = currentCol + dy[i];

            if (newRow >= 0 && newRow < rows &&
                newCol >= 0 && newCol < cols &&
                distance[newRow][newCol] == previousDistance) {

                currentRow = newRow;
                currentCol = newCol;
                break;
            }
        }
    }

    
    for (int i = 0; i < rows; i++) {
        free(distance[i]);
    }

    free(distance);

    return 1;
}

int readInt(const char* message, int* value){
    char buffer[100];
    char* end;
    printf("%s", message);
    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return -1;

    }
    if (strchr(buffer, '\n') == NULL) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return 0;
    }
    errno = 0;
    long num = strtol(buffer, &end, 10);
    while (isspace((unsigned char)*end)) {
        end++;
    }
    if (end == buffer || *end != '\0' || errno == ERANGE || num < INT_MIN || num > INT_MAX) {
        return 0;
    }
    if (num ==-1){
        return -1;
    }
    *value = (int)num;
    return 1;
}


int main(){
    setlocale(LC_ALL, ".UTF-8");
    srand(time(NULL));
    int rows, cols;
    int startRow, startCol, finishRow, finishCol;
    int wallProbability;
    int choice;
    while (1){
        printf("\n===== АЛГОРИТМ ПОИСКА ПУТЕЙ В ЛАБИРИНТЕ (ВОЛНОВОЙ) =====\n");
        printf("1. Создать лабиринт\n");
        printf("-1. Выход\n");
        int result = readInt("Ваш выбор: ", &choice);
        if (result == -1) {
            printf("Выход из программы.\n");
            return 0;
        }
        else if (result ==0 || (choice != 1 && choice != -1)){
            printf("Ошибка: введите 1 или -1.\n");
            continue;
        }
        
        result = readInt("Введите количество строк (от 1 до 100): ", &rows);
        if (result==0 || rows <=0 || rows > 100 || result == -1){
            printf("Ошибка: введите полоижительное целое число.\n");
            continue;
        }
        result = readInt("Введите количество столбцов (от 1 до 100): ", &cols);
        if (result==0 || cols <=0 || cols > 100 || result == -1){
            printf("Ошибка: введите полоижительное целое число.\n");
            continue;
        }
        result = readInt("Введите вероятность появления стены (от 0 до 100): ", &wallProbability);
        if (result==0 || wallProbability < 0 || wallProbability > 100 || result == -1){
            printf("Ошибка: введите целое число от 0 до 100.\n");
            continue;
        }
        result = readInt("Введите начальную строку:", &startRow);
        if (result==0 || startRow <=0 || startRow > rows || result == -1){
            printf("Ошибка: введите полоижительное целое число.\n");
            continue;
        }
        result = readInt("Введите начальный столбец:", &startCol);
        if (result==0 || startCol <=0 || startCol > cols || result == -1){
            printf("Ошибка: введите полоижительное целое число.\n");
            continue;
        }
        result = readInt("Введите конечную строку:", &finishRow);

        if (result==0 || finishRow <=0 || finishRow > rows || result == -1){
            printf("Ошибка: введите полоижительное целое число.\n");
            continue;
        }
        result = readInt("Введите конечный столбец:", &finishCol);
        if (result==0 || finishCol <=0 || finishCol > cols || result == -1){
            printf("Ошибка: введите полоижительное целое число.\n");
            continue;
        }
    
    startRow--;
    startCol--;
    finishRow--;
    finishCol--;

    int** maze = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        maze[i] = (int*)malloc(cols * sizeof(int));
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            maze[i][j] = rand() % 100 < wallProbability ? 1 : 0; 
        }
    }
    maze[startRow][startCol] = 0;
    maze[finishRow][finishCol] = 0; 

    auto startTime = std::chrono::high_resolution_clock::now();

int pathLength = waveAlgorithm(
    maze, rows, cols,
    startRow, startCol,
    finishRow, finishCol,
    &pathLength
);

auto endTime = std::chrono::high_resolution_clock::now();

double executionTime = std::chrono::duration<double, std::milli>(
    endTime - startTime
).count();

if (pathLength == -1) {
    printf("Ошибка выделения памяти для алгоритма.\n");
}
else if (pathLength == 0) {
    printf("Путь не найден.\n");
}
else {
    printf("Длина найденного пути: %d\n", pathLength);
}

printf("Время выполнения алгоритма: %.6f мс\n", executionTime);
     

    printf("Сгенерированный лабиринт:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (i == startRow && j == startCol) {
                printf("S ");
            } else if (i == finishRow && j == finishCol) {
                printf("F ");
            } else if (maze[i][j] == 2) {
                printf("* ");
            } else {
                printf("%d ", maze[i][j]);
            }
        }
        printf("\n");
    }
    
    for (int i = 0; i < rows; i++) {
        free(maze[i]);
    }
    free(maze);\
}
    return 0; 
}