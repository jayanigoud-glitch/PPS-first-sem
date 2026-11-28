/*
 * PPS Question 4: Safe route-label input and exact string search.
 *
 * Every label has a 32-byte buffer, including '\0'; therefore at most
 * 31 input bytes are accepted. A 31-byte line followed by newline is valid.
 * A line longer than 31 bytes is fully drained and rejected, so its leftover
 * characters cannot become the next input.
 *
 * fgets() does NOT guarantee that a newline was read. The routine below
 * checks the next character when the buffer fills without a newline.
 * Exact comparisons use strcmp(), so matching is case-sensitive and spaces
 * after the first space remain significant.
 */
#include <stdio.h>
#include <string.h>

#define LABEL_SIZE 32

/*
 * Return 1 for a complete valid line, 0 for an overlong line or EOF.
 * The caller's buffer is always terminated when a line is accepted.
 */
int readLabel(const char *prompt, char buffer[LABEL_SIZE])
{
    size_t len;
    int ch;

    printf("%s", prompt);

    if (fgets(buffer, LABEL_SIZE, stdin) == NULL)
        return 0;

    len = strlen(buffer);

    /* Normal case: newline was stored by fgets(). */
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
        return 1;
    }

    /*
     * No newline in the buffer. Check the next input character:
     * newline/EOF means the line fitted exactly; any other character
     * proves truncation. Drain the rest of that same line if truncated.
     */
    ch = getchar();

    if (ch == '\n' || ch == EOF)
        return 1;

    while (ch != '\n' && ch != EOF)
        ch = getchar();

    buffer[0] = '\0';
    return 0;
}

int main(void)
{
    char routeLabel[LABEL_SIZE];
    char searchLabel[LABEL_SIZE];
    char displayLabel[LABEL_SIZE];
    int result;

    if (!readLabel("Enter route label (maximum 31 characters): ", routeLabel)) {
        printf("Rejected: route label is too long or input ended.\n");
        return 1;
    }

    if (!readLabel("Enter exact route label to search: ", searchLabel)) {
        printf("Rejected: search label is too long or input ended.\n");
        return 1;
    }

    result = strcmp(routeLabel, searchLabel);

    if (result == 0)
        printf("Exact match found.\n");
    else
        printf("No exact match. Labels are case-sensitive.\n");

    /* Assemble a display label in a fixed-size buffer, checking the result. */
    result = snprintf(displayLabel, sizeof displayLabel, "%s", routeLabel);
    if (result < 0 || (size_t)result >= sizeof displayLabel) {
        printf("Display label does not fit.\n");
        return 1;
    }

    printf("Display label: [%s]\n", displayLabel);
    printf("Stored bytes including terminator: %lu\n",
           (unsigned long)(strlen(displayLabel) + 1));

    return 0;
}
