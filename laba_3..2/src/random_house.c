#include "generation.h"
#include "generation_settings.h"
#include <stdlib.h>
#include <string.h>

#define COUNT(array) (sizeof(array) / sizeof(*(array)))

static int random_number(int min, int max)
{
    return min + rand() % (max - min + 1);
}

House generate_house()
{
    char *developers[] = {"Маяк", "СтройДом", "Горизонт", "СеверСтрой", "Квартал"};
    char *districts[] = {"Парковый", "Сосновый бор", "Северный", "Заречье", "Центр"};
    int levels[] = {3, 5, 9, 12, 16, 17, 22, 25};

    House house = {0};

    strcpy(house.developer, developers[rand() % COUNT(developers)]);
    strcpy(house.district, districts[rand() % COUNT(districts)]);

    house.floors = levels[rand() % COUNT(levels)];

    if (house.floors > MONOLITH_LIMIT)
        house.material = MONOLITH;
    else
        house.material = random_number(PANEL, MONOLITH);

    int year = OTHER_FIRST_YEAR;

    if (house.material == MONOLITH)
        year = MONOLITH_FIRST_YEAR;

    house.year = year + rand() % YEAR_SPAN;
    house.lift = house.floors > LIFT_LIMIT;
    house.chute = house.lift && random_number(0, 1);

    int entrances = random_number(MIN_ENTRANCES, MAX_ENTRANCES);
    int flats = random_number(MIN_FLATS_PER_FLOOR, MAX_FLATS_PER_FLOOR);

    house.flats = house.floors * entrances * flats;
    house.area = random_number(MIN_AREA_HUNDREDTHS,
                               MAX_AREA_HUNDREDTHS) / 100.0;

    return house;
}