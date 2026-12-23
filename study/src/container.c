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