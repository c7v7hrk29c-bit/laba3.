#include "test.h"

int main()
{
    FILE *stream = tmpfile();
    CHECK(stream != NULL);
    Container list;
    init(&list);
    size_t count = 33;

    int result = generate_data(stream, count);
    CHECK(result == 0);
    rewind(stream);
    result = read_csv(stream, &list);

    CHECK(result == 0);
    CHECK(length(&list) == count);

    for (size_t i = 0; i < count; i++) {
        House *house = at(&list, i);

        CHECK(house != NULL);
        CHECK(house->year >= 1970 && house->year <= 2025);
        CHECK(house->area >= 30 && house->area <= 110);
        CHECK(house->flats >= house->floors);
    }

    clear(&list);
    CHECK(fclose(stream) == 0);
    return 0;
}
