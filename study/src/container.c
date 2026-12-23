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
        .last = last,
        .insert = insert,
        .push_front = push_front,
        .push_back = push_back,
        .erase = erase,
        .pop_front = pop_front,
        .pop_back = pop_back,
        .clear = clear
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

int insert(Container *list, size_t index, House value)
{
    if (index > list->size) {
        fprintf(stderr, "Неверная позиция вставки.\n");
        return 1;
    }

    Block *current_block = list->last;

    if (index == list->size)
        index = current_block ? current_block->used : 0;
    else
        current_block = locate(list, &index);

    if (!current_block ||
        current_block->used == sizeof current_block->data /
                               sizeof *current_block->data) {

        Block *new_block = (Block *)malloc(sizeof *new_block);

        if (!new_block) {
            fprintf(stderr, "Нет памяти для блока.\n");
            return 1;
        }

        new_block->previous_block = current_block;
        new_block->next_block = current_block ?
            current_block->next_block : NULL;

        if (new_block->next_block)
            new_block->next_block->previous_block = new_block;
        else
            list->last = new_block;

        if (!current_block) {
            list->first = current_block = new_block;
            current_block->used = 0;
        } else {
            current_block->next_block = new_block;
            new_block->used = current_block->used / 2;
            current_block->used -= new_block->used;

            memcpy(new_block->data,
                   current_block->data + current_block->used,
                   new_block->used * sizeof value);

            if (index >= current_block->used) {
                index -= current_block->used;
                current_block = new_block;
            }
        }
    }

    memmove(current_block->data + index + 1,
            current_block->data + index,
            (current_block->used - index) * sizeof value);

    current_block->data[index] = value;
    ++current_block->used;
    ++list->size;

    return 0;
}

int push_front(Container *list, House value)
{
    return insert(list, 0, value);
}

int push_back(Container *list, House value)
{
    return insert(list, list->size, value);
}
static void remove_block(Container *list, Block *current_block)
{
    if (current_block->previous_block)
        current_block->previous_block->next_block =
            current_block->next_block;
    else
        list->first = current_block->next_block;

    if (current_block->next_block)
        current_block->next_block->previous_block =
            current_block->previous_block;
    else
        list->last = current_block->previous_block;

    free(current_block);
}

int erase(Container *list, size_t index)
{
    Block *current_block = locate(list, &index);

    if (!current_block) {
        fprintf(stderr, "Нет элемента для удаления.\n");
        return 1;
    }

    --current_block->used;
    --list->size;

    memmove(current_block->data + index,
            current_block->data + index + 1,
            (current_block->used - index) * sizeof(House));

    if (!current_block->used)
        remove_block(list, current_block);

    return 0;
}

int pop_front(Container *list)
{
    return erase(list, 0);
}

int pop_back(Container *list)
{
    return erase(list, list->size ? list->size - 1 : 0);
}

void clear(Container *list)
{
    while (list->first)
        remove_block(list, list->first);

    init(list);
}