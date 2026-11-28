/*
 * Question 3: Bus-by-seat occupancy matrix, spare-seat report and searching.
 * Maximum: 8 buses, 8 seats per bus. Occupancy: 0 = free, 1 = occupied.
 *
 * Search options:
 * 1. Sequential search on original route-ID array.
 * 2. Binary search on a sorted COPY (original array is not changed).
 * 3. Sequential search on an unsorted COPY.
 *
 * Duplicate rule: return the matching bus with the SMALLEST original index.
 * Cancellation uses the exact original bus index and seat index, NOT route ID;
 * therefore duplicate route IDs cannot cause the wrong seat to be freed.
 */
#include <stdio.h>

#define MAX_BUSES 8
#define MAX_SEATS 8
#define MAX_INPUT 40

typedef struct {
    int routeId;
    int originalIndex;
} RouteEntry;

void sortCopy(RouteEntry a[], int n) {
    int i, j;
    RouteEntry key;

    /* Insertion sort by route ID, then original index for deterministic ties. */
    for (i = 1; i < n; i++) {
        key = a[i];
        j = i - 1;
        while (j >= 0 &&
               (a[j].routeId > key.routeId ||
                (a[j].routeId == key.routeId &&
                 a[j].originalIndex > key.originalIndex))) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}

int sequentialSearch(const int routeIds[], int n, int key) {
    int i;
    for (i = 0; i < n; i++) {
        if (routeIds[i] == key)
            return i; /* First matching original index. */
    }
    return -1;
}

int binarySearchFirst(const RouteEntry sorted[], int n, int key) {
    int low = 0, high = n - 1, answer = -1;

    /* Lower-bound style search finds the first duplicate in sorted order. */
    while (low <= high) {
        int mid = low + (high - low) / 2;
        if (sorted[mid].routeId >= key) {
            if (sorted[mid].routeId == key)
                answer = sorted[mid].originalIndex;
            high = mid - 1;
        } else {
            low = mid + 1;
        }
    }
    return answer;
}

void reportSpareSeats(const int occupancy[MAX_BUSES][MAX_SEATS],
                      const int capacities[], const int routeIds[], int buses) {
    int b, s, freeSeats;
    printf("\\nSpare-seat report:\\n");
    for (b = 0; b < buses; b++) {
        freeSeats = 0;
        for (s = 0; s < capacities[b]; s++) {
            if (occupancy[b][s] == 0)
                freeSeats++;
        }
        printf("Bus %d (Route ID %d): %d spare seat(s)\\n",
               b, routeIds[b], freeSeats);
    }
}

int main(void) {
    int occupancy[MAX_BUSES][MAX_SEATS] = {{0}};
    int routeIds[MAX_BUSES], capacities[MAX_BUSES];
    int routeCopy[MAX_INPUT];
    RouteEntry sorted[MAX_INPUT];
    int buses, b, s, strategy, key, found;
    int cancelBus, cancelSeat;

    printf("Enter number of buses (0-%d): ", MAX_BUSES);
    if (scanf("%d", &buses) != 1 || buses < 0 || buses > MAX_BUSES ||
        buses > MAX_INPUT) {
        printf("Invalid bus count.\\n");
        return 1;
    }

    for (b = 0; b < buses; b++) {
        printf("\\nBus %d: enter integer route ID and capacity (1-%d): ",
               b, MAX_SEATS);
        if (scanf("%d %d", &routeIds[b], &capacities[b]) != 2 ||
            capacities[b] < 1 || capacities[b] > MAX_SEATS) {
            printf("Invalid route ID/capacity.\\n");
            return 1;
        }

        for (s = 0; s < capacities[b]; s++) {
            printf("Seat %d occupancy (0=free, 1=occupied): ", s);
            if (scanf("%d", &occupancy[b][s]) != 1 ||
                (occupancy[b][s] != 0 && occupancy[b][s] != 1)) {
                printf("Invalid occupancy value.\\n");
                return 1;
            }
        }
    }

    reportSpareSeats(occupancy, capacities, routeIds, buses);

    /* Make independent copies for the requested search alternatives. */
    for (b = 0; b < buses; b++) {
        routeCopy[b] = routeIds[b];
        sorted[b].routeId = routeIds[b];
        sorted[b].originalIndex = b;
    }
    sortCopy(sorted, buses);

    printf("\\nEnter route ID to search: ");
    if (scanf("%d", &key) != 1) {
        printf("Invalid key.\\n");
        return 1;
    }

    printf("Choose search: 1=sequential original, 2=binary sorted copy, "
           "3=sequential unsorted copy: ");
    if (scanf("%d", &strategy) != 1 || strategy < 1 || strategy > 3) {
        printf("Invalid search choice.\\n");
        return 1;
    }

    if (strategy == 1) {
        found = sequentialSearch(routeIds, buses, key);
    } else if (strategy == 2) {
        found = binarySearchFirst(sorted, buses, key);
    } else {
        found = sequentialSearch(routeCopy, buses, key);
    }

    if (found == -1)
        printf("Route ID %d was not found.\\n", key);
    else
        printf("Route ID %d found at original bus index %d.\\n", key, found);

    printf("\\nCancellation: enter original bus index and seat index, "
           "or -1 -1 to skip: ");
    if (scanf("%d %d", &cancelBus, &cancelSeat) != 2) {
        printf("Invalid cancellation input.\\n");
        return 1;
    }

    if (cancelBus == -1 && cancelSeat == -1) {
        printf("No booking cancelled.\\n");
    } else if (cancelBus < 0 || cancelBus >= buses ||
               cancelSeat < 0 || cancelSeat >= capacities[cancelBus]) {
        printf("Invalid original bus/seat location. Nothing changed.\\n");
    } else if (occupancy[cancelBus][cancelSeat] == 0) {
        printf("That seat is already free. Nothing changed.\\n");
    } else {
        /* Only the exact booked seat is released. */
        occupancy[cancelBus][cancelSeat] = 0;
        printf("Cancelled: bus index %d, seat index %d is now free.\\n",
               cancelBus, cancelSeat);
    }

    reportSpareSeats(occupancy, capacities, routeIds, buses);
    return 0;
}
