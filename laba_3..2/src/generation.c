#include "generation.h"
#include "csv.h"

int generate_data(FILE *output_stream, size_t house_count)
{
    for (size_t i = 0; i < house_count; i++) {
        House house = generate_house();

        if (write_csv(output_stream, &house))
            return 1;
    }

    return 0;
}