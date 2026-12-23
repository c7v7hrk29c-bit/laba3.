#include "csv.h"
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <math.h>

int read_line(FILE *input_stream, char **line)
{
    size_t used = 0, capacity = 128;
    char *text = (char *)malloc(capacity * sizeof *text);
    *line = NULL;
    if (!text) {
        fprintf(stderr, "Нет памяти для строки.\n");
        return 1;
    }
    int character;
    while ((character = fgetc(input_stream)) != EOF && character != '\n') {
        if (character == 0) {
            free(text);
            fprintf(stderr, "Нулевой байт внутри строки.\n");
            return 1;
        }
        if (used == capacity - 1) {
            char *resized_buffer = capacity <= SIZE_MAX / 2 ? (char *)realloc(text, capacity * 2 * sizeof *text) : NULL;
            if (!resized_buffer) {
                free(text);
                fprintf(stderr, "Не удалось увеличить буфер.\n");
                return 1;
            }
            text = resized_buffer;
            capacity *= 2;
        }
        text[used++] = (char)character;
    }
    if (ferror(input_stream)) {
        free(text);
        fprintf(stderr, "Ошибка чтения потока.\n");
        return 1;
    }
    if (character == EOF && !used) {
        free(text);
        return 0;
    }
    if (used && text[used - 1] == '\r')
        --used;
    text[used] = '\0';
    *line = text;
    return 0;
}

