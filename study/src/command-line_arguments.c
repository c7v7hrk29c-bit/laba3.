#include "command-line_arguments.h"
#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <string.h>

static int parse_count(char *text, size_t *number)
{
    char *end_pointer;
    errno = 0;
    uintmax_t value = strtoumax(text, &end_pointer, 10);
    if (*text < '0' || *text > '9' || *end_pointer || errno || value > SIZE_MAX || !value) {
        fprintf(stderr, "Количество домов должно быть положительным целым числом.\n");
        return 1;
    }
    *number = (size_t)value;
    return 0;
}

