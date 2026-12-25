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
#include <vector>
#include <algorithm>
#include <string>
#include <filesystem>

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
int** createMaze(int rows, int cols) {
    int** maze = (int**)malloc(rows * sizeof(int*));

    if (maze == NULL) {
        return NULL;
    }

    for (int i = 0; i < rows; i++) {
        maze[i] = (int*)malloc(cols * sizeof(int));

        if (maze[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(maze[j]);
            }

            free(maze);
            return NULL;
        }
    }

    return maze;
}
void freeMaze(int** maze, int rows) {
    if (maze == NULL) {
        return;
    }

    for (int i = 0; i < rows; i++) {
        free(maze[i]);
    }

    free(maze);
}


int generatePerfectMaze(int** maze, int rows, int cols) {
    int logicalRows = (rows + 1) / 2 + (rows % 2 == 0);
    int logicalCols = (cols + 1) / 2 + (cols % 2 == 0);

    int* visited = (int*)calloc(logicalRows * logicalCols, sizeof(int));

    if (visited == NULL) {
        return 0;
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            maze[i][j] = 1;
        }
    }

    auto getRow = [rows, logicalRows](int index) {
        if (rows % 2 == 0 && index == logicalRows - 1) {
            return rows - 1;
        }
        return index * 2;
    };

    auto getCol = [cols, logicalCols](int index) {
        if (cols % 2 == 0 && index == logicalCols - 1) {
            return cols - 1;
        }
        return index * 2;
    };

    std::vector<std::pair<int, int>> stack;

    int startRow = 0;
    int startCol = 0;

    visited[0] = 1;
    maze[0][0] = 0;

    stack.push_back({startRow, startCol});

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    while (!stack.empty()) {
        int currentRow = stack.back().first;
        int currentCol = stack.back().second;

        int neighbors[4];
        int neighborCount = 0;

        for (int i = 0; i < 4; i++) {
            int newRow = currentRow + dx[i];
            int newCol = currentCol + dy[i];

            if (newRow < 0 || newRow >= logicalRows ||
                newCol < 0 || newCol >= logicalCols) {
                continue;
            }

            int index = newRow * logicalCols + newCol;

            if (visited[index] == 0) {
                neighbors[neighborCount++] = i;
            }
        }

        if (neighborCount == 0) {
            stack.pop_back();
            continue;
        }

        int direction = neighbors[rand() % neighborCount];

        int newRow = currentRow + dx[direction];
        int newCol = currentCol + dy[direction];

        int physicalRow = getRow(currentRow);
        int physicalCol = getCol(currentCol);

        int nextPhysicalRow = getRow(newRow);
        int nextPhysicalCol = getCol(newCol);

        if (physicalRow != nextPhysicalRow) {
            int step = (nextPhysicalRow > physicalRow) ? 1 : -1;

            for (int i = physicalRow; i != nextPhysicalRow; i += step) {
                maze[i][physicalCol] = 0;
            }
        }
        else {
            int step = (nextPhysicalCol > physicalCol) ? 1 : -1;

            for (int j = physicalCol; j != nextPhysicalCol; j += step) {
                maze[physicalRow][j] = 0;
            }
        }

        maze[nextPhysicalRow][nextPhysicalCol] = 0;

        visited[newRow * logicalCols + newCol] = 1;

        stack.push_back({newRow, newCol});
    }

    free(visited);

    return 1;
}

int loadMazeFromFile(int*** maze, int* rows, int* cols, const char* filename) {

    FILE* file = fopen(filename, "r");

    if (file == NULL) {
        printf("Не удалось открыть файл %s.\n", filename);
        return 0;
    }

    if (fscanf(file, "%d %d", rows, cols) != 2 ||
        *rows <= 0 || *rows > 100 ||
        *cols <= 0 || *cols > 100) {

        printf("Ошибка формата файла.\n");
        fclose(file);
        return 0;
    }

    *maze = createMaze(*rows, *cols);

    if (*maze == NULL) {
        fclose(file);
        return -2;
    }

    for (int i = 0; i < *rows; i++) {
        for (int j = 0; j < *cols; j++) {

            if (fscanf(file, "%d", &(*maze)[i][j]) != 1 ||
                ((*maze)[i][j] != 0 && (*maze)[i][j] != 1)) {

                printf("Ошибка данных в файле.\n");

                freeMaze(*maze, *rows);
                *maze = NULL;

                fclose(file);
                return 0;
            }
        }
    }

    fclose(file);

    return 1;
}

int saveMazeToFile(int** maze, int rows, int cols, const char* filename) {
    FILE* file = fopen(filename, "w");

    if (file == NULL) {
        printf("Не удалось создать файл.\n");
        return 0;
    }

    fprintf(file, "%d %d\n", rows, cols);

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            fprintf(file, "%d ", maze[i][j]);
        }
        fprintf(file, "\n");
    }

    fclose(file);

    printf("Лабиринт сохранён в файле %s.\n", filename);
    return 1;
}

int saveMazeUi(int** maze, int rows, int cols) {
    int choice;
    int result;

    while (1) {
        result = readInt(
            "\nСохранить лабиринт в файл? (1 - да, 0 - нет): ",
            &choice
        );

        if (result == -1) {
            return -1;
        }

        if (result == 1 && (choice == 0 || choice == 1)) {
            break;
        }

        printf("Ошибка: введите 1 или 0.\n");
    }

    if (choice == 0) {
        printf("Сохранение отменено.\n");
        return 0;
    }

    
    char name[100];
    char filename[105];

    while (1) {
        printf("\n===== СОХРАНЕНИЕ ЛАБИРИНТА =====\n");
        printf("Введите имя файла без расширения и пути.\n");
        printf("Например: my_maze, Лабиринт_1, maze-2026\n");
        printf("Допускаются буквы, цифры, пробел, дефис и подчёркивание.\n");
        printf("Расширение .txt добавится автоматически.\n");
        printf("Введите имя: ");

        if (fgets(name, sizeof(name), stdin) == NULL) {
            return -1;
        }

        if (strchr(name, '\n') == NULL) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            printf("Ошибка: имя слишком длинное.\n");
            continue;
        }

        name[strcspn(name, "\n")] = '\0';
        if (strcmp(name, "q") == 0 || strcmp(name, "Q") == 0) {
             printf("Сохранение отменено. Возврат в меню.\n");
            return 0;
        }
        int length = strlen(name);

        if (length >= 4 &&
            (name[length - 4] == '.') &&
            (tolower((unsigned char)name[length - 3]) == 't') &&
            (tolower((unsigned char)name[length - 2]) == 'x') &&
            (tolower((unsigned char)name[length - 1]) == 't')) {
            name[length - 4] = '\0';
            length -= 4;
        }

        if (length == 0 || length > 95) {
            printf("Ошибка: имя должно содержать от 1 до 95 символов.\n");
            continue;
        }

        if (name[0] == ' ' || name[length - 1] == ' ') {
            printf("Ошибка: имя не должно начинаться или заканчиваться пробелом.\n");
            continue;
        }

        int invalid = 0;

        for (int i = 0; i < length; i++) {
            unsigned char ch = (unsigned char)name[i];

            if (ch >= 128) {
                continue;
            }

            if (!isalnum(ch) && ch != ' ' && ch != '_' && ch != '-') {
                invalid = 1;
                break;
            }
        }

        if (invalid) {
            printf("Ошибка: обнаружены недопустимые символы.\n");
            printf("Используйте буквы, цифры, пробел, дефис или подчёркивание.\n");
            continue;
        }

        char reserved[100];
        snprintf(reserved, sizeof(reserved), "%s", name);

        for (int i = 0; reserved[i] != '\0'; i++) {
            reserved[i] = (char)toupper((unsigned char)reserved[i]);
        }

        if (strcmp(reserved, "CON") == 0 ||
            strcmp(reserved, "PRN") == 0 ||
            strcmp(reserved, "AUX") == 0 ||
            strcmp(reserved, "NUL") == 0 ||
            (strlen(reserved) == 4 &&
             (strncmp(reserved, "COM", 3) == 0 ||
              strncmp(reserved, "LPT", 3) == 0) &&
             reserved[3] >= '1' && reserved[3] <= '9')) {
            printf("Ошибка: это имя зарезервировано системой Windows.\n");
            continue;
        }

        snprintf(filename, sizeof(filename), "%s.txt", name);
        break;
    }

    return saveMazeToFile(maze, rows, cols, filename);

}

void saveResults(int** maze, int rows, int cols,
                 int startRow, int startCol,
                 int finishRow, int finishCol,
                 int pathResult, int pathLength,
                 double executionTime) {

    FILE* file = fopen("result.txt", "w");

    if (file == NULL) {
        printf("Не удалось создать файл result.txt.\n");
        return;
    }

    fprintf(file, "РЕЗУЛЬТАТЫ РАБОТЫ ПРОГРАММЫ\n\n");

    fprintf(file, "Размер лабиринта: %d x %d\n", rows, cols);

    fprintf(file, "Начальная позиция: (%d, %d)\n",
            startRow + 1, startCol + 1);

    fprintf(file, "Конечная позиция: (%d, %d)\n\n",
            finishRow + 1, finishCol + 1);

    fprintf(file, "ЛАБИРИНТ:\n");

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {

            if (i == startRow && j == startCol) {
                fprintf(file, "S ");
            }
            else if (i == finishRow && j == finishCol) {
                fprintf(file, "F ");
            }
            else if (maze[i][j] == 2) {
                fprintf(file, "* ");
            }
            else {
                fprintf(file, "%d ", maze[i][j]);
            }
        }

        fprintf(file, "\n");
    }

    fprintf(file, "\n");

    if (pathResult == 1) {
        fprintf(file, "Длина найденного пути: %d шагов\n", pathLength);
    }
    else if (pathResult == 0) {
        fprintf(file, "Путь не найден.\n");
    }
    else {
        fprintf(file, "Ошибка выполнения алгоритма.\n");
    }

    fprintf(file, "Время выполнения: %.6f мс\n", executionTime);

    fclose(file);

    printf("Результаты сохранены в result.txt.\n");
}


int getTxtFiles(std::vector<std::string>& files) {
    namespace fs = std::filesystem;

    std::error_code error;

    for (const auto& entry : fs::directory_iterator(".", error)) {
        if (error) {
            return 0;
        }

        if (!entry.is_regular_file(error)) {
            continue;
        }

        if (error) {
            return 0;
        }

        std::string extension = entry.path().extension().string();

        std::transform(
            extension.begin(),
            extension.end(),
            extension.begin(),
            [](unsigned char c) {
                return (char)tolower(c);
            }
        );

        if (extension == ".txt") {
            files.push_back(entry.path().filename().string());
        }
    }

    if (error) {
        return 0;
    }

    std::sort(files.begin(), files.end());

    return 1;
}



int LoadMazeUi(int*** maze, int* rows, int* cols) {
    int choice;

    printf("\n===== СПОСОБ ЗАГРУЗКИ ЛАБИРИНТА =====\n");
    printf("1. Выбрать файл из списка\n");
    printf("2. Ввести имя файла вручную\n");
    printf("-1. Возврат в меню\n");

    int inputResult = readInt("Выберите способ: ", &choice);

    if (inputResult == -1) {
        return 0;
    }

    if (inputResult != 1 || (choice != 1 && choice != 2)) {
        printf("Ошибка: выберите 1 или 2.\n");
        return 0;
    }

    
    if (choice == 1) {
        while (1) {
            std::vector<std::string> files;

            if (!getTxtFiles(files)) {
                printf("Ошибка при поиске файлов.\n");
                return -1;
            }

            if (files.empty()) {
                printf("В текущей папке нет TXT-файлов.\n");
                return 0;
            }

            printf("\n===== ВЫБОР ФАЙЛА ДЛЯ ЗАГРУЗКИ =====\n");

            for (int i = 0; i < (int)files.size(); i++) {
                printf("%d. %s\n", i + 1, files[i].c_str());
            }

            printf("\nВведите номер файла или q для возврата: ");

            char buffer[100];

            if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
                return 0;
            }

            if (strchr(buffer, '\n') == NULL) {
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                printf("Ошибка: слишком длинный ввод.\n");
                continue;
            }

            buffer[strcspn(buffer, "\n")] = '\0';

            if (strcmp(buffer, "q") == 0 || strcmp(buffer, "Q") == 0) {
                return 0;
            }

            char* end;
            errno = 0;
            long fileChoice = strtol(buffer, &end, 10);

            while (isspace((unsigned char)*end)) {
                end++;
            }

            if (errno == ERANGE || end == buffer || *end != '\0' ||
                fileChoice < 1 || fileChoice > (long)files.size()) {
                printf("Ошибка: выберите номер из списка или введите q.\n");
                continue;
            }

            const char* filename = files[fileChoice - 1].c_str();

            int result = loadMazeFromFile(maze, rows, cols, filename);

            if (result == 1) {
                printf("Лабиринт успешно загружен из файла %s.\n", filename);
                printf("Размер лабиринта: %d строк x %d столбцов.\n",
                       *rows, *cols);
                return 1;
            }

            if (result == -2) {
                return -2;
            }

            printf("Файл %s не содержит корректную матрицу лабиринта.\n",
                   filename);
            printf("Попробуйте выбрать другой файл или введите q.\n");
        }
    }

  
    if (choice == 2) {
        while (1) {
            char filename[256];

            printf("\n===== РУЧНАЯ ЗАГРУЗКА ЛАБИРИНТА =====\n");
            printf("Введите имя файла вместе с расширением .txt.\n");
            printf("Например: my_maze.txt\n");
            printf("Введите q для возврата в меню.\n");
            printf("Имя файла: ");

            if (fgets(filename, sizeof(filename), stdin) == NULL) {
                return 0;
            }

            if (strchr(filename, '\n') == NULL) {
                int c;
                while ((c = getchar()) != '\n' && c != EOF);
                printf("Ошибка: имя файла слишком длинное.\n");
                continue;
            }

            filename[strcspn(filename, "\n")] = '\0';

            if (strcmp(filename, "q") == 0 || strcmp(filename, "Q") == 0) {
                return 0;
            }

            int length = strlen(filename);

            if (length < 5 ||
                filename[length - 4] != '.' ||
                tolower((unsigned char)filename[length - 3]) != 't' ||
                tolower((unsigned char)filename[length - 2]) != 'x' ||
                tolower((unsigned char)filename[length - 1]) != 't') {
                printf("Ошибка: укажите имя файла с расширением .txt.\n");
                continue;
            }

            int invalid = 0;

            for (int i = 0; i < length; i++) {
                if (filename[i] == '/' || filename[i] == '\\') {
                    invalid = 1;
                    break;
                }
            }

            if (invalid) {
                printf("Ошибка: вводить нужно только имя файла без пути.\n");
                continue;
            }

            int result = loadMazeFromFile(maze, rows, cols, filename);

            if (result == 1) {
                printf("Лабиринт успешно загружен из файла %s.\n", filename);
                printf("Размер лабиринта: %d строк x %d столбцов.\n",
                       *rows, *cols);
                return 1;
            }

            if (result == -2) {
                return -2;
            }

            printf("Не удалось загрузить файл %s.\n", filename);
            printf("Проверьте имя файла и попробуйте снова.\n");
        }
    }

    return 0;
}



int main() {
    setlocale(LC_ALL, ".UTF-8");
    srand(time(NULL));

    while (1) {
        int rows = 0, cols = 0;
        int startRow, startCol, finishRow, finishCol;
        int choice, inputMethod;
        int result;
        int** maze = NULL;

        printf("\n===== АЛГОРИТМ ПОИСКА ПУТЕЙ В ЛАБИРИНТЕ =====\n");
        printf("1. Создать лабиринт\n");
        printf("-1. Выход\n");

        result = readInt("Ваш выбор: ", &choice);

        if (result == -1) {
            printf("Выход из программы.\n");
            return 0;
        }

        if (result != 1 || choice != 1) {
            printf("Ошибка: введите 1 или -1.\n");
            continue;
        }

        printf("\n===== СПОСОБ ЗАДАНИЯ ЛАБИРИНТА =====\n");
        printf("1. Случайная генерация\n");
        printf("2. Ручной ввод с клавиатуры\n");
        printf("3. Загрузка из файла\n");
        printf("-1. Возврат в меню\n");

        result = readInt("Выберите способ: ", &inputMethod);

        if (result != 1 || inputMethod < 1 || inputMethod > 3) {
            printf("Ошибка: выберите вариант от 1 до 3.\n");
            continue;
        }

        if (inputMethod == 1) {
            result = readInt("Введите количество строк: ", &rows);

            if (result != 1 || rows <= 0 || rows > 100) {
                printf("Ошибка: размер должен быть от 1 до 100.\n");
                continue;
            }

            result = readInt("Введите количество столбцов: ", &cols);

            if (result != 1 || cols <= 0 || cols > 100) {
                printf("Ошибка: размер должен быть от 1 до 100.\n");
                continue;
            }

            maze = createMaze(rows, cols);

            if (maze == NULL) {
                printf("Ошибка выделения памяти.\n");
                continue;
            }

            if (!generatePerfectMaze(maze, rows, cols)) {
                printf("Ошибка выделения памяти для генерации лабиринта.\n");
                freeMaze(maze, rows);
                continue;
            }

            if (saveMazeUi(maze, rows, cols) == -1) {
                freeMaze(maze, rows);
                return 0;
            }
        }

        else if (inputMethod == 2) {
            result = readInt("Введите количество строк: ", &rows);

            if (result != 1 || rows <= 0 || rows > 100) {
                printf("Ошибка: размер должен быть от 1 до 100.\n");
                continue;
            }

            result = readInt("Введите количество столбцов: ", &cols);

            if (result != 1 || cols <= 0 || cols > 100) {
                printf("Ошибка: размер должен быть от 1 до 100.\n");
                continue;
            }

            maze = createMaze(rows, cols);

            if (maze == NULL) {
                printf("Ошибка выделения памяти.\n");
                continue;
            }

            printf("\nВведите элементы лабиринта:\n");
            printf("0 — свободная клетка, 1 — стена.\n");

            for (int i = 0; i < rows; i++) {
                for (int j = 0; j < cols; j++) {
                    int value;

                    while (1) {
                        printf("Элемент [%d][%d]: ", i + 1, j + 1);

                        result = readInt("", &value);

                        if (result != 1 || (value != 0 && value != 1)) {
                            printf("Ошибка: введите 0 или 1.\n");
                            continue;
                        }

                        maze[i][j] = value;
                        break;
                    }
                }
            }

            if (saveMazeUi(maze, rows, cols) == -1) {
                freeMaze(maze, rows);
                return 0;
            }
        }

        else if (inputMethod == 3) {
            int fileResult = LoadMazeUi(&maze, &rows, &cols);

            if (fileResult == -2) {
                printf("Ошибка выделения памяти.\n");
                continue;
            }

            if (fileResult != 1) {
                printf("Возврат к выбору способа задания лабиринта.\n");
                continue;
            }
        }

        startRow = 0;
        startCol = 0;
        finishRow = rows - 1;
        finishCol = cols - 1;

        maze[startRow][startCol] = 0;
        maze[finishRow][finishCol] = 0;

        int pathLength = -1;

        printf("\nИсходный лабиринт:\n");

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (i == startRow && j == startCol) {
                    printf("S ");
                }
                else if (i == finishRow && j == finishCol) {
                    printf("F ");
                }
                else {
                    printf("%d ", maze[i][j]);
                }
            }

            printf("\n");
        }

        auto startTime = std::chrono::high_resolution_clock::now();

        int pathResult = waveAlgorithm(
            maze, rows, cols,
            startRow, startCol,
            finishRow, finishCol,
            &pathLength
        );

        auto endTime = std::chrono::high_resolution_clock::now();

        double executionTime =
            std::chrono::duration<double, std::milli>(
                endTime - startTime
            ).count();

        if (pathResult == -1) {
            printf("\nОшибка выделения памяти для алгоритма.\n");
        }
        else if (pathResult == 0) {
            printf("\nПуть не найден.\n");
        }
        else {
            printf("\nКратчайший путь найден!\n");
            printf("Длина пути: %d шагов\n", pathLength);
        }

        printf("Время выполнения алгоритма: %.6f мс\n", executionTime);

        if (pathResult == 1) {
            printf("\nЛабиринт после прохождения:\n");
        }
        else {
            printf("\nЛабиринт после выполнения алгоритма:\n");
        }

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (i == startRow && j == startCol) {
                    printf("S ");
                }
                else if (i == finishRow && j == finishCol) {
                    printf("F ");
                }
                else if (maze[i][j] == 2) {
                    printf("* ");
                }
                else {
                    printf("%d ", maze[i][j]);
                }
            }

            printf("\n");
        }

        int saveChoice;

        while (1) {
            result = readInt(
                "\nСохранить результаты в result.txt? (1 - да, 0 - нет): ",
                &saveChoice
            );

            if (result == 1 && (saveChoice == 0 || saveChoice == 1)) {
                break;
            }

            printf("Ошибка: введите 1 или 0.\n");
        }

        if (saveChoice == 1) {
            saveResults(
                maze, rows, cols,
                startRow, startCol,
                finishRow, finishCol,
                pathResult, pathLength,
                executionTime
            );
        }

        freeMaze(maze, rows);
    }

    return 0;
}
