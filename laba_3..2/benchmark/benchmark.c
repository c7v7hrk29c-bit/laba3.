#include "header.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum {
    SERIES = 15,
    TARGET_MS = 150,
    LIMIT = 64
};

typedef int (*Sort)(Container *, Comparator, bool);
static int measure(House *houses, int n, int repeats,
                   Sort sort, Comparator compare,
                   double *ms)
{
    Container lists[LIMIT];
    double ticks = 0;

    for (int left = repeats; left > 0; ) {
        int count = left < LIMIT ? left : LIMIT;
        int error = 0;
        for (int i = 0; i < count; ++i)
            init(&lists[i]);
        for (int i = 0; i < count && !error; ++i)
            error = from_array(&lists[i], houses, n);

        if (!error) {
            clock_t start = clock();
            for (int i = 0; i < count && !error; ++i)
                error = sort(&lists[i], compare, false);

            clock_t end = clock();
            if (start == (clock_t)-1 ||
                end == (clock_t)-1 ||
                end < start) {
                error = 1;
            } else {
                ticks += (double)end - start;
            }
        }
        for (int i = 0; i < count; ++i)
            clear(&lists[i]);
        if (error)
            return 1;
        left -= count;
    }
    *ms = 1000.0 * ticks / CLOCKS_PER_SEC;
    return 0;
}
static int calibrate(House *houses, int n,
                     Sort sort, Comparator compare)
{
    for (int k = 1; k <= 65536; k *= 2) {
        double ms;

        if (measure(houses, n, k, sort, compare, &ms))
            return 0;

        if (ms >= 20) {
            int repeats =
                (int)(TARGET_MS * (double)k / ms + 0.5);

            return repeats > 0 ? repeats : 1;
        }
    }
    return 0;
}

int main()
{
    srand(15);
    Comparator compare = choose_compare("year");
    House houses[640];

    if (!compare ||
        puts("n,mode,run,shell_ms,patience_ms,shell_k,patience_k,hz") < 0) {
        fprintf(stderr, "Ошибка запуска.\n");
        return 1;
    }

    for (int n = 32; n <= 640; n += 32) {
        fprintf(stderr, "Домов: %d / 640\n", n);

        for (int mode = 0; mode <= 1; ++mode) {
            for (int i = 0; i < n; ++i)
                houses[i] = generate_house();

            int a = calibrate(houses, n,
                              shell_sort, compare);
            int b = calibrate(houses, n,
                              patience_sort, compare);
            if (!a || !b) {
                fprintf(stderr, "Ошибка пробного замера.\n");
                return 1;
            }

            for (int run = 1; run <= SERIES; ++run) {
                if (mode == 1) {
                    for (int i = 0; i < n; ++i)
                        houses[i] = generate_house();
                }
                double x, y;
                if (measure(houses, n, a,
                            shell_sort, compare, &x) ||
                    measure(houses, n, b,
                            patience_sort, compare, &y) ||
                    x <= 0 || y <= 0 ||
                    printf("%d,%d,%d,%.12g,%.12g,%d,%d,%ld\n",
                           n, mode, run, x / a, y / b,
                           a, b, (long)CLOCKS_PER_SEC) < 0 ||
                    fflush(stdout)) {
                    fprintf(stderr,
                            "Ошибка измерения или записи.\n");
                    return 1;
                }
            }
        }
    }
    return 0;
}