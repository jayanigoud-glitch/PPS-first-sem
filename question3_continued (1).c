/*
 * PPS Question 3 (continued: parts c, d and e)
 * Campus shuttle bus-seat occupancy and route-ID searching.
 *
 * Search comparison:
 * - Sequential search: O(n) per query, no preparation.
 * - Binary search: O(log n) per query after sorting a COPY in O(n log n).
 * For one/few queries, sequential search is usually simpler. For many queries,
 * sorting once and reusing the sorted copy can be worthwhile.
 *
 * Duplicate rule: return the FIRST matching bus in original input order.
 * Cancellation rule: use the original bus index AND seat index, never route ID.
 * Thus duplicate route IDs cannot cause a different bus/seat to be released.
 */
#include <stdio.h>

#define MAX_BUSES 8
#define MAX_SEATS 8

typedef struct {
    int routeId;
    int originalBusIndex;
} RouteItem;

void sortRouteCopy(RouteItem a[], int n)
{
    int i, j;
    RouteItem key;

    /* Insertion sort: equal IDs are ordered by original bus index. */
    for (i = 1; i < n; i++) {
        key = a[i];
        j = i - 1;
        while (j >= 0 &&
              (a[j].routeId > key.routeId ||
              (a[j].routeId == key.routeId &&
               a[j].originalBusIndex > key.originalBusIndex))) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

int sequentialSearch(const int ids[], int n, int key)
{
    int i;
    for (i = 0; i < n; i++)
        if (ids[i] == key)
            return i;                 /* First original occurrence. */
    return -1;
}

int binarySearchFirst(const RouteItem sorted[], int n, int key)
{
    int low = 0, high = n - 1, answer = -1;

    /* Lower-bound search: finds the first equal key in sorted order. */
    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (sorted[mid].routeId >= key) {
            if (sorted[mid].routeId == key)
                answer = sorted[mid].originalBusIndex;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return answer;
}

void showSpareSeats(const int occupied[MAX_BUSES][MAX_SEATS],
                    const int capacity[], const int routeId[], int buses)
{
    int b, s, spare;

    printf("\nSpare seats by bus:\n");
    for (b = 0; b < buses; b++) {
        spare = 0;
        for (s = 0; s < capacity[b]; s++)
            if (occupied[b][s] == 0)
                spare++;

        printf("Bus index %d, route %d: %d spare seat(s)\n",
               b, routeId[b], spare);
    }
}

int main(void)
{
    int occupied[MAX_BUSES][MAX_SEATS] = {{0}};
    int routeId[MAX_BUSES], capacity[MAX_BUSES];
    RouteItem sorted[MAX_BUSES];
    int buses, b, s, key, choice, found;
    int cancelBus, cancelSeat;

    printf("Number of buses (0-%d): ", MAX_BUSES);
    if (scanf("%d", &buses) != 1 || buses < 0 || buses > MAX_BUSES) {
        printf("Invalid bus count.\n");
        return 1;
    }

    for (b = 0; b < buses; b++) {
        printf("\nBus %d: enter integer route ID and capacity (1-%d): ",
               b, MAX_SEATS);
        if (scanf("%d %d", &routeId[b], &capacity[b]) != 2 ||
            capacity[b] < 1 || capacity[b] > MAX_SEATS) {
            printf("Invalid route ID or capacity.\n");
            return 1;
        }

        for (s = 0; s < capacity[b]; s++) {
            printf("Seat %d (0=free, 1=occupied): ", s);
            if (scanf("%d", &occupied[b][s]) != 1 ||
                (occupied[b][s] != 0 && occupied[b][s] != 1)) {
                printf("Invalid occupancy value.\n");
                return 1;
            }
        }

        sorted[b].routeId = routeId[b];
        sorted[b].originalBusIndex = b;
    }

    showSpareSeats(occupied, capacity, routeId, buses);

    /* Sort only the auxiliary array; routeId[] remains in original order. */
    sortRouteCopy(sorted, buses);

    printf("\nRoute ID to search: ");
    if (scanf("%d", &key) != 1) {
        printf("Invalid search key.\n");
        return 1;
    }

    printf("Search method (1=sequential, 2=binary on sorted copy): ");
    if (scanf("%d", &choice) != 1 || (choice != 1 && choice != 2)) {
        printf("Invalid search method.\n");
        return 1;
    }

    if (choice == 1)
        found = sequentialSearch(routeId, buses, key);
    else
        found = binarySearchFirst(sorted, buses, key);

    if (found == -1)
        printf("Route ID %d not found.\n", key);
    else
        printf("Route ID %d found at original bus index %d.\n", key, found);

    printf("\nCancellation: enter ORIGINAL bus index and seat index "
           "(or -1 -1 to skip): ");
    if (scanf("%d %d", &cancelBus, &cancelSeat) != 2) {
        printf("Invalid cancellation coordinates.\n");
        return 1;
    }

    if (cancelBus == -1 && cancelSeat == -1) {
        printf("No cancellation requested.\n");
    } else if (cancelBus < 0 || cancelBus >= buses ||
               cancelSeat < 0 || cancelSeat >= capacity[cancelBus]) {
        printf("Invalid coordinates; occupancy unchanged.\n");
    } else if (occupied[cancelBus][cancelSeat] == 0) {
        printf("Seat is already free; occupancy unchanged.\n");
    } else {
        occupied[cancelBus][cancelSeat] = 0;
        printf("Cancelled exactly bus %d, seat %d.\n",
               cancelBus, cancelSeat);
    }

    showSpareSeats(occupied, capacity, routeId, buses);
    return 0;
}
