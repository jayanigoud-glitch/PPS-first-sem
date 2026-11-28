/*
 * Question 2: Calculate shuttle rider fares until the end marker.
 * End marker: distance = -1.
 * Status: Y = student, N = non-student, U = unknown.
 * Unknown status is rejected BEFORE any fare is calculated or accumulated.
 * Both applicable adjustments are applied: peak +10, student -5.
 */
#include <stdio.h>

int main(void) {
    double distance, fare, total = 0.0;
    char studentStatus, peakStatus;
    int accepted = 0, rejected = 0;

    printf("Enter each rider's distance, student status (Y/N/U), and peak status (Y/N).\\n");
    printf("Enter distance -1 to finish.\\n");

    while (1) {
        printf("\\nDistance: ");
        if (scanf("%lf", &distance) != 1) {
            printf("Invalid input.\\n");
            return 1;
        }

        if (distance == -1.0)
            break;

        printf("Student status (Y/N/U): ");
        if (scanf(" %c", &studentStatus) != 1) {
            printf("Invalid input.\\n");
            return 1;
        }

        printf("Peak period (Y/N): ");
        if (scanf(" %c", &peakStatus) != 1) {
            printf("Invalid input.\\n");
            return 1;
        }

        /* Validate first: no partial fare calculation for unknown status. */
        if (studentStatus != 'Y' && studentStatus != 'y' &&
            studentStatus != 'N' && studentStatus != 'n') {
            printf("Rejected: unknown/invalid student status. No fare added.\\n");
            rejected++;
            continue;
        }

        if (peakStatus != 'Y' && peakStatus != 'y' &&
            peakStatus != 'N' && peakStatus != 'n') {
            printf("Rejected: invalid peak-period status. No fare added.\\n");
            rejected++;
            continue;
        }

        if (distance < 0.0) {
            printf("Rejected: distance cannot be negative.\\n");
            rejected++;
            continue;
        }

        /* Base fare is selected from mutually exclusive distance bands. */
        if (distance <= 5.0)
            fare = 20.0;
        else if (distance <= 15.0)
            fare = 35.0;
        else
            fare = 55.0;

        /* Apply both adjustments only after all input has been validated. */
        if (peakStatus == 'Y' || peakStatus == 'y')
            fare += 10.0;

        if (studentStatus == 'Y' || studentStatus == 'y')
            fare -= 5.0;

        printf("Fare = Rs. %.2f\\n", fare);
        total += fare;
        accepted++;
    }

    printf("\\nAccepted riders: %d\\n", accepted);
    printf("Rejected riders: %d\\n", rejected);
    printf("Total fare collected: Rs. %.2f\\n", total);

    return 0;
}
