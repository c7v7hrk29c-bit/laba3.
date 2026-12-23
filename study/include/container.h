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
    int (*insert)(Container *list, size_t index, House value);
int (*push_front)(Container *list, House value);
int (*push_back)(Container *list, House value);
int (*erase)(Container *list, size_t index);
int (*pop_front)(Container *list);
int (*pop_back)(Container *list);
void (*clear)(Container *list);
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
int insert(Container *list, size_t index, House value);
int push_front(Container *list, House value);
int push_back(Container *list, House value);
int erase(Container *list, size_t index);
int pop_front(Container *list);
int pop_back(Container *list);
void clear(Container *list);