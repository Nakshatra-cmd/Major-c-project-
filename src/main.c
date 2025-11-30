#include <stdio.h>
#include "attendance.h"

/* main:
 * - Collects input from user:
 *     1) Total number of classes conducted
 *     2) Number of classes attended
 * - Validates inputs for basic correctness:
 *     - total must be > = 0
 *     - attended must be >=0 and <= total
 * - Calls displayReport to print results.
 */
int main(void) {
    Attendance a;

    /* Prompt the user for total classes */
    printf("Enter total number of classes conducted: ");
    if (scanf("%d", &a.total) != 1) {
        /* scanf failed to parse an integer */
        printf("Invalid input: expected an integer for total classes.\n");
        return 1;
    }

    /* Prompt the user for attended classes */
    printf("Enter number of classes attended: ");
    if (scanf("%d", &a.attended) != 1) {
        /* scanf failed to parse an integer */
        printf("Invalid input: expected an integer for attended classes.\n");
        return 1;
    }

    /* Basic input validation and helpful error messages */
    if (a.total < 0) {
        printf("Invalid input: total number of classes cannot be negative.\n");
        return 1;
    }
    if (a.attended < 0) {
        printf("Invalid input: attended classes cannot be negative.\n");
        return 1;
    }
    if (a.attended > a.total) {
        printf("Invalid input: attended classes cannot exceed total classes.\n");
        return 1;
    }

    /* Everything validated — produce the attendance report */
    displayReport(a);

    return 0;
}
