/*
 * PPS Question 5: Seat reservation function and output-pointer alias guard.
 *
 * Contract:
 * - seat row/column indices start at zero.
 * - Invalid coordinates, occupied seat, NULL output, or aliased output
 *   pointers cause rejection.
 * - The two output pointers must refer to distinct objects.
 * - On every rejection, the occupancy matrix and output variables remain
 *   unchanged.
 * - On success, the selected seat becomes occupied, fare is set, and
 *   accepted is set to 1.
 *
 * Returning a status code separately makes failure reasons explicit.
 */
#include <stdio.h>

#define ROWS 4
#define COLS 4
#define SHUTTLE_FARE 35

enum ReserveResult {
    RESERVE_OK = 0,
    RESERVE_BAD_ARGUMENT,
    RESERVE_OUTPUT_ALIAS,
    RESERVE_OCCUPIED
};

enum ReserveResult reserveSeat(int occupied[ROWS][COLS],
                               int row,
                               int col,
                               int *fareOut,
                               int *acceptedOut)
{
    int newFare = SHUTTLE_FARE;
    int newAccepted = 1;

    /* Validate all arguments before changing the matrix or outputs. */
    if (occupied == NULL || fareOut == NULL || acceptedOut == NULL)
        return RESERVE_BAD_ARGUMENT;

    /*
     * Same-address outputs cannot hold two independent values.
     * Reject before any side effect. Compare as void pointers.
     */
    if ((void *)fareOut == (void *)acceptedOut)
        return RESERVE_OUTPUT_ALIAS;

    if (row < 0 || row >= ROWS || col < 0 || col >= COLS)
        return RESERVE_BAD_ARGUMENT;

    if (occupied[row][col] != 0)
        return RESERVE_OCCUPIED;

    /* Commit only after all rejection conditions have passed. */
    occupied[row][col] = 1;
    *fareOut = newFare;
    *acceptedOut = newAccepted;

    return RESERVE_OK;
}

const char *resultText(enum ReserveResult result)
{
    switch (result) {
        case RESERVE_OK:          return "Reservation accepted";
        case RESERVE_BAD_ARGUMENT:return "Rejected: invalid argument/coordinates";
        case RESERVE_OUTPUT_ALIAS:return "Rejected: output pointers alias";
        case RESERVE_OCCUPIED:    return "Rejected: seat already occupied";
        default:                  return "Rejected: unknown result";
    }
}

int main(void)
{
    int occupied[ROWS][COLS] = {{0}};
    int row, col, fare = -1, accepted = -1;
    enum ReserveResult result;
    int r, c;

    /* Normal non-aliasing call: independent output variables. */
    printf("Enter seat row and column (0-%d, 0-%d): ", ROWS - 1, COLS - 1);
    if (scanf("%d %d", &row, &col) != 2) {
        printf("Invalid input.\n");
        return 1;
    }

    result = reserveSeat(occupied, row, col, &fare, &accepted);
    printf("%s\n", resultText(result));

    if (result == RESERVE_OK)
        printf("Fare = Rs. %d, accepted = %d\n", fare, accepted);
    else
        printf("Outputs remain fare=%d, accepted=%d; matrix unchanged.\n",
               fare, accepted);

    /*
     * Explicit alias demonstration: both outputs point to the same int.
     * The function must reject this call without changing occupancy.
     */
    {
        int sameOutput = 777;
        int before[ROWS][COLS];

        for (r = 0; r < ROWS; r++)
            for (c = 0; c < COLS; c++)
                before[r][c] = occupied[r][c];

        result = reserveSeat(occupied, 0, 0, &sameOutput, &sameOutput);
        printf("\nAliasing test: %s\n", resultText(result));
        printf("Shared output value remains %d\n", sameOutput);

        printf("Occupancy unchanged by alias rejection: ");
        {
            int unchanged = 1;
            for (r = 0; r < ROWS; r++)
                for (c = 0; c < COLS; c++)
                    if (before[r][c] != occupied[r][c])
                        unchanged = 0;
            printf("%s\n", unchanged ? "YES" : "NO");
        }
    }

    printf("\nFinal occupancy matrix (1=reserved, 0=free):\n");
    for (r = 0; r < ROWS; r++) {
        for (c = 0; c < COLS; c++)
            printf("%d ", occupied[r][c]);
        printf("\n");
    }

    return 0;
}
