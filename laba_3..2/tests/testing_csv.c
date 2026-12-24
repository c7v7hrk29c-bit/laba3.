#include "test.h"

int main()
{
    FILE *stream = tmpfile();
    CHECK(stream != NULL);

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

    int result = write_csv(stream, &house);
    CHECK(result == 0);
    rewind(stream);
    result = read_csv(stream, &list);

    CHECK(result == 0);
    CHECK(length(&list) == 1);
    House *copy = first(&list);

    CHECK(copy != NULL);
    CHECK(strcmp(copy->developer, house.developer) == 0);
    CHECK(strcmp(copy->district, house.district) == 0);
    CHECK(copy->material == house.material);
    CHECK(copy->year == house.year);
    CHECK(copy->flats == house.flats);
    CHECK(copy->floors == house.floors);
    CHECK(copy->area == house.area);
    CHECK(copy->lift == house.lift);
    CHECK(copy->chute == house.chute);

    clear(&list);
    CHECK(fclose(stream) == 0);

    return 0;
}