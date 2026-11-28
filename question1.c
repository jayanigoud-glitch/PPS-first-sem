/*
 * Question 1: Shortest and longest observed campus-shuttle route duration.
 * Tie rule: the FIRST occurrence is retained for both minimum and maximum.
 * A duration of -1 means cancelled and is ignored. Zero routes are allowed.
 */
#include <stdio.h>

#define MAX_ROUTES 100

int main(void) {
    int n, i, routeNo, duration;
    int minDuration = 0, maxDuration = 0;
    int minRoute = 0, maxRoute = 0;
    int observed = 0;

    printf("Enter number of routes (0-%d): ", MAX_ROUTES);
    if (scanf("%d", &n) != 1 || n < 0 || n > MAX_ROUTES) {
        printf("Invalid number of routes.\\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        printf("Enter route number and duration in minutes (-1 if cancelled): ");
        if (scanf("%d %d", &routeNo, &duration) != 2) {
            printf("Invalid input.\\n");
            return 1;
        }

        if (duration == -1) {
            printf("Route %d is cancelled; ignored.\\n", routeNo);
            continue;
        }

        if (duration <= 0) {
            printf("Invalid duration for route %d. Duration must be positive or -1.\\n",
                   routeNo);
            continue;
        }

        if (!observed) {
            minDuration = maxDuration = duration;
            minRoute = maxRoute = routeNo;
            observed = 1;
        } else {
            /* Strict comparisons preserve the first route when durations tie. */
            if (duration < minDuration) {
                minDuration = duration;
                minRoute = routeNo;
            }
            if (duration > maxDuration) {
                maxDuration = duration;
                maxRoute = routeNo;
            }
        }
    }

    if (!observed) {
        printf("\\nNo observed routes are available.\\n");
    } else {
        printf("\\nShortest: %d minutes (Route %d)\\n", minDuration, minRoute);
        printf("Longest : %d minutes (Route %d)\\n", maxDuration, maxRoute);
        printf("Tie rule: first occurrence is reported.\\n");
    }

    return 0;
}
