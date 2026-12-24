#include "test.h"

int main()
{
    Options options;

    char *sort[] = {"houses", "-s", "-t", "D", "-a", "patience"};

    int result = parse_arguments(6, sort, &options);

    CHECK(result == 0);
    CHECK(options.mode == SORT);
    CHECK(options.descending == true);
    CHECK(options.patience == true);


    char *generate[] = {"houses", "-g", "12"};

    result = parse_arguments(3, generate, &options);

    CHECK(result == 0);
    CHECK(options.mode == GENERATE);
    CHECK(options.number == 12);


    char *print[] = {"houses", "-P"};

    result = parse_arguments(2, print, &options);

    CHECK(result == 0);
    CHECK(options.mode == PRINT);

    return 0;
}