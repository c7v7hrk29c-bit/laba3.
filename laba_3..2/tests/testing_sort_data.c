#include "test.h"

enum {
    FIRST_YEAR = 2000,
    LAST_YEAR = 2020,
    HOUSE_COUNT = LAST_YEAR - FIRST_YEAR + 1
};

int main()
{
    Container list;
    Container result;
    init(&list);
    init(&result);

    for (int year = FIRST_YEAR; year <= LAST_YEAR; year++) {
        House house = generate_house();
        house.year = year;

        CHECK(push_back(&list, house) == 0);
    }
    Options options = {
        .patience = true,
        .descending = true,
        .compare = choose_compare("year")
    };

    CHECK(options.compare != NULL);
    FILE *stream = tmpfile();
    CHECK(stream != NULL);

    int status = sort_data(stream, &list, &options);
    CHECK(status == 0);

    rewind(stream);
    status = read_csv(stream, &result);
    CHECK(status == 0);
    CHECK(length(&result) == HOUSE_COUNT);

    for (int i = 0; i < HOUSE_COUNT; i++) {
        House *house = at(&result, i);

        CHECK(house != NULL);
        CHECK(house->year == LAST_YEAR - i);
    }
    clear(&list);
    clear(&result);
    CHECK(fclose(stream) == 0);
    return 0;
}