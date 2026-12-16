# Manual Test Plan — Stages 1–4

Run from Visual Studio 2022 using `Ctrl + F5`. Use test accounts and disposable data.

## Stage 1 & 2
| ID | Test | Expected result |
|---|---|---|
| T01 | Start without JSON files | Required JSON files are created as empty arrays. |
| T02 | Register and restart | Account remains saved and can log in. |
| T03 | Register same email with different casing | Duplicate is rejected. |
| T04 | Enter invalid registration/profile data | The field is requested again. |
| T05 | Edit profile and change password | Changes persist; current password is required. |
| T06 | Log out | Session ends and login menu is shown. |

## Stage 3 — Schedule
| ID | Test | Expected result |
|---|---|---|
| T07 | Create an appointment with valid date and times | Appointment is saved. |
| T08 | Enter appointment end time equal to or earlier than start | Input is rejected and requested again. |
| T09 | Create overlapping appointments | Existing appointment is shown; user can cancel or save anyway. |
| T10 | Create back-to-back appointments | No conflict warning is shown. |
| T11 | View appointments by day and week | Only appointments in the selected date range are shown. |
| T12 | Create a task with High/Medium/Low priority | Task is saved as Pending. |
| T13 | Change task status to In Progress and Completed | Status is saved and displayed. |
| T14 | Set a task due date/time in the past and view tasks | Task is automatically marked Overdue unless Completed. |
| T15 | Create a timed task inside an appointment | Warning is displayed; task can still be saved. |
| T16 | Filter tasks by status, priority, and category | Only matching tasks are shown. |
| T17 | Add, rename, and delete a task category | Operations work; a category used by a task cannot be deleted. |
| T18 | Create, edit, and delete an event of each type | Personal, Professional, and Academic are accepted. |
| T19 | Log in as another user | Schedule items and categories from the first user are not visible. |

## Stage 4 — Goals
| ID | Test | Expected result |
|---|---|---|
| T20 | Create and edit a goal | Title, description, and target date persist. |
| T21 | Link a task to a goal twice | First link succeeds; duplicate link is rejected. |
| T22 | Link another user's task or a non-task item | Link is rejected. |
| T23 | Link four tasks and complete two | Goal progress displays 50%. |
| T24 | Complete all linked tasks | Progress becomes 100% and goal status becomes Completed. |
| T25 | View a goal with no linked tasks | Progress displays 0%. |
| T26 | Unlink a task | Progress is recalculated using remaining linked tasks. |
| T27 | Archive a goal | Status remains Archived. |
| T28 | Delete a goal and confirm | Goal and its linked tasks are deleted. |
| T29 | Delete a task linked to a goal | Task is deleted, links are removed, and progress is recalculated. |
| T30 | Log in as another user | Goals and linked tasks remain private to their owner. |

These are manual tests. Automated acceptance tests are planned for the final testing stage.

## Stage 5 – Financial Management
1. Verify the eight predefined categories are available for each user.
2. Add two custom categories with the same name; the duplicate must be rejected.
3. Attempt to delete a predefined category; deletion must be rejected.
4. Attempt to delete a custom category used by an expense; deletion must be rejected until expenses are reassigned.
5. Create an overall budget and a category budget for overlapping dates; both may coexist.
6. Create two overlapping budgets for the same category; the second must be rejected.
7. Create an expense with zero/negative amount, more than two decimal places, or a future date; each must be rejected.
8. Edit and delete an expense, then verify totals and budget remaining amounts recalculate.
9. Reach the configured budget threshold; verify one threshold alert appears, then verify it does not repeat while still above the threshold.
10. Exceed 100% of a budget; verify one overspending alert appears.
11. Lower spending below a threshold by editing/deleting an expense, then cross it again; verify the alert can fire again.
12. Filter financial summaries by date range and verify totals by category.
13. Register a second user and verify that user cannot see the first user's categories, budgets, or expenses.

## Stage 6 – Reminders and Dashboard
1. Add reminders at event time, 1 hour, 1 day, and 1 week before.
2. Verify reminders can be attached to appointments, events and timed tasks; untimed tasks must not be selectable.
3. Verify a due reminder creates one in-app notification and is not delivered repeatedly.
4. Keep the application running while a reminder becomes due; verify background polling delivers it without requiring menu navigation.
5. Restart the application and verify reminders and notifications persist.
6. Verify the dashboard shows appointments/events in the next seven days, pending/in-progress/overdue tasks, active goals and budget status.
7. Verify dashboard and reminder data are isolated per user.

## Integration regression
1. Verify registration, login, profile edit and password change still work.
2. Verify task/appointment/event CRUD and existing V3 edit semantics still work (Enter keeps values; 0 clears optional values where supported).
3. Verify deleting visible schedule items does not delete unrelated records.
4. Verify Overdue reverts to Pending when its due date is moved into the future.
5. Verify linked goal progress updates when task status changes.
