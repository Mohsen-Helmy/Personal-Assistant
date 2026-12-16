#pragma once
#include "../models/Reminder.h"
#include <vector>
class ReminderView { public: void showReminders(const std::vector<ReminderRecord>&)const; void showNotifications(const std::vector<NotificationRecord>&)const; };
