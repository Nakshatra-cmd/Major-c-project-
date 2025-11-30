#ifndef ATTENDANCE_H
#define ATTENDANCE_H

/* Attendance structure:
 * - attended: number of classes the student has attended
 * - total:    total number of classes conducted
 */
typedef struct {
    int attended;
    int total;
} Attendance;

/* calculatePercentage
 * - Input: Attendance a
 * - Output: float percentage (0.0 to 100.0)
 * - Description: Returns the attendance percentage.
 *   If total is zero, returns 0.0 to avoid division by zero.
 */
float calculatePercentage(Attendance a);

/* classesNeededFor75
 * - Input: Attendance a
 * - Output: int number of consecutive classes the student must attend
 * - Description: Computes the minimum number of additional classes the
 *   student must attend (without missing any) so that their attendance
 *   percentage becomes at least 75%.
 *   If already >= 75%, returns 0.
 */
int classesNeededFor75(Attendance a);

/* bunksLeft
 * - Input: Attendance a
 * - Output: int number of classes the student can skip (bunk) safely
 * - Description: Returns how many future classes the student could miss
 *   (assuming they do not attend those classes) while still maintaining
 *   at least 75% overall. If current % < 75, result will be negative or
 *   zero depending on logic — caller should check eligibility first.
 */
int bunksLeft(Attendance a);

/* displayReport
 * - Input: Attendance a
 * - Output: void (prints a formatted report to stdout)
 * - Description: Prints a human-readable attendance report that includes:
 *   - total classes
 *   - attended classes
 *   - current percentage
 *   - eligibility status (ELIGIBLE / NOT ELIGIBLE)
 *   - either number of classes needed to reach 75% or number of bunks left
 */
void displayReport(Attendance a);

#endif /* ATTENDANCE_H */
