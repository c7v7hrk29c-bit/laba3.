#include "container.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

struct Block {
    Block *previous_block;
    Block *next_block;
    size_t used;
    House data[16];
};

void init(Container *list)
{
    *list = (Container){0};
    list->methods = (ContainerMethods){
        .length = length,
        .at = at,
        .first = first,
        .last = last
    };
}

size_t length(Container *list)
{
    return list->size;
}

static Block *locate(Container *list, size_t *index)
{
    Block *current_block = list->first;

    while (current_block && *index >= current_block->used) {
        *index -= current_block->used;
        current_block = current_block->next_block;
    }

    return current_block;
}

House *at(Container *list, size_t index)
{
    Block *current_block = locate(list, &index);

    return current_block ? &current_block->data[index] : NULL;
}

House *first(Container *list)
{
    return list->first ? &list->first->data[0] : NULL;
}

House *last(Container *list)
{
    return list->last
        ? &list->last->data[list->last->used - 1]
        : NULL;
}