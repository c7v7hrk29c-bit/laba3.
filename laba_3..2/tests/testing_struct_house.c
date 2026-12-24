#include "test.h"

int main()
{
    Material material = PANEL;

    char *result = material_name(material);

    CHECK(result != NULL);
    CHECK(strcmp(result, "панельный") == 0);


    material = BRICK;

    result = material_name(material);

    CHECK(result != NULL);
    CHECK(strcmp(result, "кирпичный") == 0);


    material = MONOLITH;

    result = material_name(material);

    CHECK(result != NULL);
    CHECK(strcmp(result, "монолитный") == 0);

    return 0;
}