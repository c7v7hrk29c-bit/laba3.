#include "test.h"

int main()
{
    House first = {.year = 1985, .area = 52.75};
    House second = {.year = 1990, .area = 52.50};

    Comparator compare = choose_compare("year");
    CHECK(compare != NULL);

    int result = compare(&first, &second);

    CHECK(result < 0);

    compare = choose_compare("area");
    CHECK(compare != NULL);
    result = compare(&first, &second);

    CHECK(result > 0);


    compare = choose_compare("year");
    CHECK(compare != NULL);

    result = compare(&first, &first);
    CHECK(result == 0);
    compare = choose_compare("unknown");

    CHECK(compare == NULL);

    return 0;
}