#include <stdio.h>
#include "attendance.h"

/* calculatePercentage:
 * - If a.total == 0, return 0.0 to avoid division by zero.
 * - Normal case: (attended * 100.0) / totalx
 */
float calculatePercentage(Attendance a) {
    if (a.total == 0) {
        /* No classes conducted yet -> define attendance as 0.0% */
        return 0.0f;
    }
    /* Multiply by 100.0 to get percentage in floating point */
    return (a.attended * 100.0f) / a.total;
}

/* classesNeededFor75:
 * - We need to find the smallest non-negative integer req such that:
 *     (attended + req) / (total + req) >= 0.75
 * - Approach: iterate req = 0, 1, 2, ... until condition met.
 * - This loop is safe because required req is finite and small for realistic inputs.
 */
int classesNeededFor75(Attendance a) {
    /* If already at or above 75%, no extra classes required */
    float current = calculatePercentage(a);
    if (current >= 75.0f) {
        return 0;
    }

    int req = 0;
    /* Keep testing successive req values until percentage reaches 75% */
    while (1) {
        /* Compute hypothetical new percentage after attending req more classes */
        int newAttended = a.attended + req;
        int newTotal = a.total + req;

        /* Avoid division by zero though newTotal > 0 for req >= 0 unless total==0 and req==0 handled above */
        if (newTotal == 0) {
            req++;
            continue;
        }

        float newPercentage = (newAttended * 100.0f) / newTotal;
        if (newPercentage >= 75.0f) {
            return req;
        }
        req++;
        /* In pathological inputs this continues, but for valid integer inputs it will converge. */
    }

    /* Should never reach here; return req as fallback */
    return req;
}

/* bunksLeft:
 * - We want maximum k >= 0 such that:
 *     attended / (total + k) >= 0.75
 *   i.e., the student does not attend the next k classes (skips them),
 *   while their 'attended' count stays the same but total increases.
 * - Approach: increment k until condition would break, then return k-1.
 * - If current percentage < 75, this function will return a value < 0
 *   after subtraction; callers should check eligibility before using result.
 */
int bunksLeft(Attendance a) {
    /* If there are no classes yet, cannot safely bunk any (conservative) */
    if (a.total == 0) {
        /* If attended==0 and total==0, treat bunks left as 0 (no basis to bunk). */
        return 0;
    }

    int k = 0;
    while (1) {
        int newTotal = a.total + k;
        if (newTotal == 0) {
            k++;
            continue;
        }

        float newPercentage = (a.attended * 100.0f) / newTotal;
        /* While percentage remains >= 75, we can increase k */
        if (newPercentage >= 75.0f) {
            k++;
            /* keep trying to see if we can skip one more */
        } else {
            /* once it would drop below 75, we cannot take k (current k makes it <75)
               so the number of safe bunks is k - 1 */
            return k - 1;
        }
    }

    /* unreachable, but keep a fallback */
    return k - 1;
}

/* displayReport:
 * - Prints a clear report with:
 *   - total, attended, percentage
 *   - if <75%: classes needed to reach 75
 *   - if >=75%: number of safe bunks left
 * - Performs basic sanity checks on inputs and prints messages accordingly.
 */
void displayReport(Attendance a) {
    /* Defensive: ensure attended is not negative and not greater than total.
       The main() program should validate input, but we check again here for safety. */
    if (a.attended < 0) a.attended = 0;
    if (a.total < 0) a.total = 0;
    if (a.attended > a.total) a.attended = a.total;

    float percentage = calculatePercentage(a);

    printf("\n------ ATTENDANCE REPORT ------\n");
    printf("Total Classes     : %d\n", a.total);
    printf("Attended Classes  : %d\n", a.attended);
    printf("Current Attendance: %.2f%%\n", percentage);

    /* Decide eligibility based on 75% threshold */
    if (percentage < 75.0f) {
        /* Not eligible: compute how many consecutive classes to attend */
        int need = classesNeededFor75(a);
        printf("Status            : NOT ELIGIBLE (below 75%%)\n");
        printf("You must attend the next %d class%s to reach 75%%.\n",
               need, (need == 1 ? "" : "es"));
    } else {
        /* Eligible: compute how many classes can be bunked safely */
        int bunks = bunksLeft(a);
        /* bunksLeft returns >=0 if safe, but clamp to 0 as safety */
        if (bunks < 0) bunks = 0;
        printf("Status            : ELIGIBLE (>= 75%%)\n");
        printf("You can safely bunk up to %d class%s and still maintain 75%%.\n",
               bunks, (bunks == 1 ? "" : "es"));
    }

    printf("-------------------------------\n");
}
