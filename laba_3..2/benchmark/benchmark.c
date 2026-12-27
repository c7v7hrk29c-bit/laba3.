#include "header.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum {
    SEED = 15,
    STEP = 32,
    MAX_HOUSES = 640,
    SERIES = 15,
    REPEATS = 5,
    MS_PER_SECOND = 1000
};

static int measure(int count, int run, Comparator compare, House *houses, int mode)
{
    Container shell[REPEATS], patience[REPEATS];
    for (int i = 0; i < REPEATS; i++) {
        init(&shell[i]);
        init(&patience[i]);
    }

    int error = 0;
    for (int i = 0; i < REPEATS && !error; i++) {
        for (int j = 0; j < count; j++) {
            House house = houses[j];
            if (push_back(&shell[i], house) ||
                push_back(&patience[i], house)) {
                error = 1;
                break;
            }
        }
    }
    clock_t start = clock();
    for (int i = 0; i < REPEATS && !error; i++)
        error = shell_sort(&shell[i], compare, false);
    clock_t middle = clock();

    for (int i = 0; i < REPEATS && !error; i++)
        error = patience_sort(&patience[i], compare, false);

    clock_t end = clock();
    for (int i = 0; i < REPEATS; i++) {
        clear(&shell[i]);
        clear(&patience[i]);
    }
    if (error) {
        fprintf(stderr, "Ошибка подготовки или сортировки данных.\n");
        return 1;
    }
    if (start == (clock_t)-1 ||
        middle == (clock_t)-1 ||
        end == (clock_t)-1 ||
        middle <= start || end <= middle) {
        fprintf(stderr, "Ошибка таймера или слишком короткая серия.\n");
        return 1;
        
    }
    double shell_ms = (double)(middle - start)
                      * MS_PER_SECOND / CLOCKS_PER_SEC;
    double patience_ms = (double)(end - middle)
                            * MS_PER_SECOND / CLOCKS_PER_SEC;
    if (printf("%d,%d,%d,%.9f,%.9f\n", count, run, mode,
           shell_ms / REPEATS,
           patience_ms / REPEATS) < 0 || fflush(stdout)) {
    fprintf(stderr, "Ошибка записи результатов.\n");
    return 1;
    }
    return 0;
}
int main()
{
    srand(SEED);
    Comparator compare = choose_compare("year");

    if (!compare || puts("n,run,mode,shell_ms,patience_ms") < 0) {
        fprintf(stderr, "Ошибка запуска измерений.\n");
        return 1;
    }
    House houses[MAX_HOUSES];
    for (int count = STEP; count <= MAX_HOUSES; count += STEP) {
        for (int j = 0; j < count; j++)
            houses[j] = generate_house();

        for (int run = 1; run <= SERIES; run++) {
            if (measure(count, run, compare, houses, 0))
                return 1;
        }
        for (int run = 1; run <= SERIES; run++) {
            for (int j = 0; j < count; j++)
                houses[j] = generate_house();

            if (measure(count, run, compare, houses, 1))
                return 1;
        }
    }
    return 0;
}