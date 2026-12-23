#include "sortings.h"
#include <stdio.h>
#include <stdlib.h>

static bool before(Container *list, size_t current_index, size_t comparison_index,
                   Comparator compare, bool descending)
{
    int order = compare(list->methods.at(list, current_index), list->methods.at(list, comparison_index));
    return descending ? order > 0 : order < 0;
}

int shell_sort(Container *list, Comparator compare, bool descending)
{
    size_t house_count = list->methods.length(list);
    for (size_t gap = house_count / 2; gap > 0; gap /= 2) {
        for (size_t current_index = gap; current_index < house_count; ++current_index) {
            size_t comparison_index = current_index;
            while (comparison_index >= gap &&
                   before(list, comparison_index, comparison_index - gap, compare, descending)) {
                if (list->methods.swap_items(list, comparison_index, comparison_index - gap))
                    return 1;
                comparison_index -= gap;
            }
        }
    }
    return 0;
}

