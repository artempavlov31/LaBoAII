#include <ctype.h>
#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

static size_t read_vertex_count(void)
{
    char input[64];
    char *end;

    fputs("Введите количество вершин: ", stdout);
    fflush(stdout);
    if (fgets(input, sizeof input, stdin) == NULL ||
        (strchr(input, '\n') == NULL && !feof(stdin))) {
        return 0;
    }

    errno = 0;
    long count = strtol(input, &end, 10);
    if (end == input || errno == ERANGE || count <= 0 || (uintmax_t)count > SIZE_MAX) {
        return 0;
    }

    while (isspace((unsigned char)*end)) {
        ++end;
    }

    return *end == '\0' ? (size_t)count : 0;
}

static void generate_matrix(int *matrix, size_t count)
{
    for (size_t row = 0; row < count; ++row) {
        for (size_t column = row + 1; column < count; ++column) {
            int edge = rand() % 2;
            matrix[row * count + column] = edge;
            matrix[column * count + row] = edge;
        }
    }
}

static void print_matrix(const int *matrix, size_t count)
{
    puts("Матрица смежности:");
    for (size_t row = 0; row < count; ++row) {
        for (size_t column = 0; column < count; ++column) {
            printf("%d%c", matrix[row * count + column], column + 1 == count ? '\n' : ' ');
        }
    }
}

static int run_lab(void)
{
    size_t count = read_vertex_count();
    if (count == 0) {
        fputs("Введите положительное целое число.\n", stderr);
        return EXIT_FAILURE;
    }

    int *matrix;
    if (count > SIZE_MAX / sizeof *matrix / count) {
        fputs("Матрица слишком большая.\n", stderr);
        return EXIT_FAILURE;
    }

    matrix = calloc(count * count, sizeof *matrix);
    if (matrix == NULL) {
        fputs("Не удалось выделить память для матрицы.\n", stderr);
        return EXIT_FAILURE;
    }

    srand((unsigned int)time(NULL));
    generate_matrix(matrix, count);
    print_matrix(matrix, count);

    free(matrix);
    return EXIT_SUCCESS;
}

int main(void)
{
#ifdef _WIN32
    UINT original_code_page = GetConsoleOutputCP();
    if (original_code_page != 0) {
        SetConsoleOutputCP(CP_UTF8);
    }
#endif

    int result = run_lab();

#ifdef _WIN32
    if (original_code_page != 0) {
        fflush(stdout);
        fflush(stderr);
        SetConsoleOutputCP(original_code_page);
    }
#endif
    return result;
}
