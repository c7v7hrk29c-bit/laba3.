#pragma once

#include "struct_house.h"
#include <stddef.h>

typedef struct Block Block;
typedef struct Container Container;

typedef struct {
    size_t (*length)(Container *list);
    House *(*at)(Container *list, size_t index);
    House *(*first)(Container *list);
    House *(*last)(Container *list);
} ContainerMethods;

struct Container {
    Block *first;
    Block *last;
    size_t size;
    ContainerMethods methods;
};
void init(Container *list);
size_t length(Container *list);
House *at(Container *list, size_t index);
House *first(Container *list);
House *last(Container *list);