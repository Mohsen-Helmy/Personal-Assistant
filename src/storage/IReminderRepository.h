#pragma once
#include "../models/Reminder.h"
#include <vector>
class IReminderRepository { public: virtual ~IReminderRepository()=default; virtual std::vector<ReminderRecord> reminders(const std::string&)const=0; virtual bool saveReminder(const ReminderRecord&)=0; virtual bool deleteReminder(const std::string&,const std::string&)=0; virtual std::vector<NotificationRecord> notifications(const std::string&)const=0; virtual bool saveNotification(const NotificationRecord&)=0; };
