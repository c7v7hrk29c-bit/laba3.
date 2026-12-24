#include "test.h"
enum {
    HOUSE_COUNT = 80,
    INSERT_INDEX = 23,
    EXTRA_FLATS = 100
};
static int prepare_list(Container *list)
{
    init(list);

    for (int i = 0; i < HOUSE_COUNT; i++) {
        House house = {.flats = i + 1};
        CHECK(push_back(list, house) == 0);
    }
    return 0;
}

static int test_empty()
{
    Container list;
    init(&list);

    CHECK(list.methods.length(&list) == 0);
    CHECK(list.methods.at(&list, 0) == NULL);
    CHECK(first(&list) == NULL);
    CHECK(last(&list) == NULL);
    return 0;
}
static int test_navigation()
{
    Container list;
    CHECK(prepare_list(&list) == 0);

    CHECK(length(&list) == HOUSE_COUNT);
    CHECK(at(&list, HOUSE_COUNT) == NULL);
    CHECK(previous(&list, first(&list)) == NULL);
    CHECK(next(&list, last(&list)) == NULL);

    for (size_t i = 1; i < HOUSE_COUNT; i++) {
        House *left = at(&list, i - 1);
        House *right = at(&list, i);

        CHECK(left != NULL && right != NULL);
        CHECK(next(&list, left) == right);
        CHECK(previous(&list, right) == left);
    }

    clear(&list);
    return 0;
}

static int test_front()
{
    Container list;
    CHECK(prepare_list(&list) == 0);

    House house = {.flats = EXTRA_FLATS};

    int result = push_front(&list, house);

    CHECK(result == 0);
    CHECK(first(&list)->flats == EXTRA_FLATS);

    result = pop_front(&list);

    CHECK(result == 0);
    CHECK(first(&list)->flats == 1);

    clear(&list);
    return 0;
}

static int test_insert_erase()
{
    Container list;
    CHECK(prepare_list(&list) == 0);
    House house = {.flats = EXTRA_FLATS};

    int result = insert(&list, INSERT_INDEX, house);
    CHECK(result == 0);
    CHECK(length(&list) == HOUSE_COUNT + 1);
    CHECK(at(&list, INSERT_INDEX)->flats == EXTRA_FLATS);
    result = erase(&list, INSERT_INDEX);

    CHECK(result == 0);
    CHECK(length(&list) == HOUSE_COUNT);
    CHECK(at(&list, INSERT_INDEX)->flats == INSERT_INDEX + 1);

    clear(&list);
    return 0;
}

static int test_pop_back()
{
    Container list;
    CHECK(prepare_list(&list) == 0);

    int result = pop_back(&list);

    CHECK(result == 0);
    CHECK(length(&list) == HOUSE_COUNT - 1);
    CHECK(last(&list)->flats == HOUSE_COUNT - 1);

    clear(&list);
    return 0;
}

static int test_swap()
{
    Container list;
    CHECK(prepare_list(&list) == 0);

    int result = swap_items(&list, 0, HOUSE_COUNT - 1);

    CHECK(result == 0);
    CHECK(first(&list)->flats == HOUSE_COUNT);
    CHECK(last(&list)->flats == 1);

    clear(&list);
    return 0;
}

static int test_array()
{
    Container list;
    CHECK(prepare_list(&list) == 0);

    House *array = NULL;

    int result = to_array(&list, &array);

    CHECK(result == 0);
    CHECK(array != NULL);
    clear(&list);
    result = from_array(&list, array, HOUSE_COUNT);

    free(array);
    array = NULL;

    CHECK(result == 0);
    CHECK(length(&list) == HOUSE_COUNT);

    for (int i = 0; i < HOUSE_COUNT; i++)
        CHECK(at(&list, i)->flats == i + 1);

    clear(&list);
    return 0;
}

static int test_remove_all()
{
    Container list;
    CHECK(prepare_list(&list) == 0);

    for (size_t count = HOUSE_COUNT; count > 0; count--) {
        int result = erase(&list, count / 2);

        CHECK(result == 0);
        CHECK(length(&list) == count - 1);
    }

    CHECK(first(&list) == NULL);
    CHECK(last(&list) == NULL);
    clear(&list);
    return 0;
}

static int test_clear()
{
    Container list;
    CHECK(prepare_list(&list) == 0);
    House house = {.flats = EXTRA_FLATS};
    clear(&list);
    clear(&list);

    CHECK(list.first == NULL);
    CHECK(list.last == NULL);
    CHECK(length(&list) == 0);

    int result = list.methods.push_front(&list, house);
    CHECK(result == 0);
    CHECK(first(&list) != NULL);
    CHECK(first(&list) == last(&list));
    CHECK(first(&list)->flats == EXTRA_FLATS);

    clear(&list);
    return 0;
}
int main()
{
    CHECK(test_empty() == 0);
    CHECK(test_navigation() == 0);
    CHECK(test_front() == 0);
    CHECK(test_insert_erase() == 0);
    CHECK(test_pop_back() == 0);
    CHECK(test_swap() == 0);
    CHECK(test_array() == 0);
    CHECK(test_remove_all() == 0);
    CHECK(test_clear() == 0);
    return 0;
}