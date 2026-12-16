#pragma once
#include "IReminderRepository.h"
#include <filesystem>
#include <mutex>
class JsonReminderRepository final:public IReminderRepository { std::filesystem::path path_; mutable std::mutex mutex_; std::vector<ReminderRecord> reminders_; std::vector<NotificationRecord> notifications_; void load(); bool flush()const; public: explicit JsonReminderRepository(std::filesystem::path); std::vector<ReminderRecord> reminders(const std::string&)const override; bool saveReminder(const ReminderRecord&)override; bool deleteReminder(const std::string&,const std::string&)override; std::vector<NotificationRecord> notifications(const std::string&)const override; bool saveNotification(const NotificationRecord&)override; };
