#include "header.h"
#include <stdlib.h>
#include <time.h>

static int load(Options *options, Container *list)
{
    char *file_path = options->input;
    if (options->mode == PRINT && !options->input) {
        if (read_line(stdin, &file_path))
            return 1;
        if (!file_path || !*file_path) {
            free(file_path);
            fprintf(stderr, "Не введено имя файла.\n");
            return 1;
        }
    }
    FILE *input_stream = file_path ? fopen(file_path, "r") : stdin;
    if (!input_stream) {
        fprintf(stderr, "Не удалось открыть файл %s для чтения.\n", file_path);
        if (!options->input)
            free(file_path);
        return 1;
    }
    if (!options->input) {
        free(file_path);
        file_path = NULL;
    }
    int error = read_csv(input_stream, list);
    if (input_stream != stdin && fclose(input_stream)) {
        fprintf(stderr, "Ошибка закрытия входного файла.\n");
        return 1;
    }
    if (error)
        return 1;
    return 0;
}

