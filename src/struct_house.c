#include "struct_house.h"

char *material_name(Material type)
{
       char *names[] = {
        [PANEL] = "панельный",
        [BRICK] = "кирпичный",
        [MONOLITH] = "монолитный"
    };
    return names[type];
}
