#include "test.h"

enum {
    HOUSE_COUNT = 64
};
static int test_sort(char *key, bool descending, bool patience)
{
    Container list;
    init(&list);
    Comparator compare = choose_compare(key);
    CHECK(compare != NULL);

    for (int i = 0; i < HOUSE_COUNT; i++) {
        House house = generate_house();
        CHECK(push_back(&list, house) == 0);
    }
    int result;
    if (patience)
        result = patience_sort(&list, compare, descending);
    else
        result = shell_sort(&list, compare, descending);

    CHECK(result == 0);
    CHECK(length(&list) == HOUSE_COUNT);

    for (size_t i = 1; i < HOUSE_COUNT; i++) {
        House *left = at(&list, i - 1);
        House *right = at(&list, i);

        CHECK(left != NULL);
        CHECK(right != NULL);

        int order = compare(left, right);

        if (descending)
            CHECK(order >= 0);
        else
            CHECK(order <= 0);
    }
    clear(&list);
    return 0;
}

static int test_empty()
{
    Container list;
    init(&list);

    Comparator compare = choose_compare("year");
    CHECK(compare != NULL);
    int shell_result = shell_sort(&list, compare, false);
    int patience_result = patience_sort(&list, compare, true);

    CHECK(shell_result == 0);
    CHECK(patience_result == 0);
    CHECK(length(&list) == 0);

    clear(&list);
    return 0;
}
int main()
{
    char *keys[] = {
        "year",
        "developer",
        "district",
        "material",
        "lift",
        "chute",
        "flats",
        "floors",
        "area"
    };

    size_t count = sizeof keys / sizeof *keys;
    CHECK(test_empty() == 0);
    for (size_t i = 0; i < count; i++) {
        CHECK(test_sort(keys[i], false, false) == 0);
        CHECK(test_sort(keys[i], true, false) == 0);
        CHECK(test_sort(keys[i], false, true) == 0);
        CHECK(test_sort(keys[i], true, true) == 0);
    }
    return 0;
}