#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

int main(){
    setlocale(LC_ALL, ".UTF-8");
    srand(time(NULL));

    int rows, cols;
    printf("Введитe количество строк: ");
    scanf("%d", &rows);
    printf("Введитe количество столбцов: ");
    scanf("%d", &cols);

    int** maze = (int**)malloc(rows * sizeof(int*));
    for (int i = 0; i < rows; i++) {
        maze[i] = (int*)malloc(cols * sizeof(int));
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            maze[i][j] = rand() % 100 <30 ? 1 : 0; 
        }
    }
    printf("Сгенерированный лабиринт:\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", maze[i][j]);
        }
        printf("\n");
    }
    
    for (int i = 0; i < rows; i++) {
        free(maze[i]);
    }
    free(maze);
    return 0;
}