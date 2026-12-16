# Personal Assistant (Stages 1–6)

## Environment
- Windows 10/11
- Visual Studio 2022 (Desktop development with C++)
- C++17, x64
- Console interface: English only
- No CMake and no external JSON package; the project uses its existing small JSON parser.

## Open and run
1. Open `PersonalAssistant.sln` in Visual Studio 2022.
2. Select `x64` and `Debug` (or `Release`).
3. Build with `Ctrl+Shift+B`.
4. Run with `Ctrl+F5`.

The application creates and uses JSON files in the `data` folder beside the executable. Visual Studio copies initial data files to the output folder only when they do not already exist. Do not overwrite the output `data` folder if you want to preserve existing records.

## Implemented stages
- Stage 1: project foundation, validation, Windows console utilities, JSON repositories.
- Stage 2: registration, login/logout, profile editing, password change, salted PBKDF2-HMAC-SHA256 password hashes, persistent login session.
- Stage 3: tasks, appointments, events, task categories, filtering and schedule conflict warnings.
- Stage 4: goals, task linking/unlinking, progress calculation, archive and deletion.
- Stage 5: predefined/custom expense categories, budgets, expenses, filtered financial summaries, budget threshold and overspending alerts.
- Stage 6: reminders for appointments, events and timed tasks; in-app notifications; dashboard.

## Data files
- `users.json`
- `schedule.json`
- `task_categories.json`
- `goals.json`
- `finance.json`
- `reminders.json`
- `session.txt` (created at runtime)

All records are filtered by the logged-in user's ID. Do not manually edit JSON files while the application is running.

## Notes
- Reminder delivery is polled by a background worker every 10 seconds while the application is running. Notifications are in-app only; no email, SMS or push service is used.
- Reminder lead times follow the SRS options: at event time, 1 hour, 1 day, or 1 week before.
- Weekly, monthly and custom budgets are represented by their selected period and explicit start/end dates. This keeps date calculations consistent for summaries and overlap checks.
- The current build was prepared for Visual Studio 2022; perform a Windows build and functional test before treating this archive as final.
