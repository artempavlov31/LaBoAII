#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>
#include <string.h>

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
    int choice;
    while (1){
        printf("\n===== ГЛАВНОЕ МЕНЮ =====\n");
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
        if (result == -1) {
            printf("Выход из программы.\n");
            return 0;
        }
        if (result==0 || rows <=0 || rows > 100){
            printf("Ошибка: введите полоижительное целое число.\n");
            continue;
        }
        result = readInt("Введите количество столбцов (от 1 до 100): ", &cols);
        if (result == -1) {
            printf("Выход из программы.\n");
            return 0;
        }
        if (result==0 || cols <=0 || cols > 100){
            printf("Ошибка: введите полоижительное целое число.\n");
            continue;
        }
        result = readInt("Введите начальную строку:", &startRow);
        if (result == -1) {
            printf("Выход из программы.\n");
            return 0;
        }
        if (result==0 || startRow <=0 || startRow > rows){
            printf("Ошибка: введите полоижительное целое число.\n");
            continue;
        }
        result = readInt("Введите начальный столбец:", &startCol);
        if (result == -1) {
            printf("Выход из программы.\n");
            return 0;
        }
        if (result==0 || startCol <=0 || startCol > cols){
            printf("Ошибка: введите полоижительное целое число.\n");
            continue;
        }
        result = readInt("Введите конечную строку:", &finishRow);
        if (result == -1) {
            printf("Выход из программы.\n");
            return 0;
        }
        if (result==0 || finishRow <=0 || finishRow > rows){
            printf("Ошибка: введите полоижительное целое число.\n");
            continue;
        }
        result = readInt("Введите конечный столбец:", &finishCol);
        if (result == -1) {
            printf("Выход из программы.\n");
            return 0;
        }
        if (result==0 || finishCol <=0 || finishCol > cols){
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
            maze[i][j] = rand() % 100 <30 ? 1 : 0; 
        }
    }
    maze[startRow][startCol] = 0;
    maze[finishRow][finishCol] = 0; 
    printf("Сгенерированный лабиринт:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (i == startRow && j == startCol) {
                printf("S ");
            } else if (i == finishRow && j == finishCol) {
                printf("F ");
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