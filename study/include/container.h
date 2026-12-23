#pragma once

#include "struct_house.h"
#include <stddef.h>

typedef struct Block Block;
typedef struct Container Container;

typedef struct {
    size_t (*length)(Container *list);
} ContainerMethods;

struct Container {
    Block *first;
    Block *last;
    size_t size;
    ContainerMethods methods;
};