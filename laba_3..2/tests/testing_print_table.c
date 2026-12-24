#include "test.h"

int main()
{
    Container list;
    init(&list);

    House house = {
        .developer = "Маяк",
        .district = "Центр",
        .material = BRICK,
        .year = 1995,
        .flats = 45,
        .floors = 5,
        .area = 52.75
    };

    CHECK(push_back(&list, house) == 0);

    FILE *stream = tmpfile();
    CHECK(stream != NULL);

    int result = print_table(stream, &list);

    CHECK(result == 0);

    rewind(stream);

    char *line = NULL;

    CHECK(read_line(stream, &line) == 0);
    CHECK(line != NULL);
    CHECK(strstr(line, "Площадь") != NULL);
    free(line);
    line = NULL;

    CHECK(read_line(stream, &line) == 0);
    CHECK(line != NULL);
    CHECK(strstr(line, "Маяк") != NULL);
    free(line);
    line = NULL;

    clear(&list);
    CHECK(fclose(stream) == 0);

    return 0;
}
