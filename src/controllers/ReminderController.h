#pragma once
#include "../storage/IReminderRepository.h"
#include <mutex>
#include <string>
class ReminderController { IReminderRepository& repo_; std::mutex mutex_; public: explicit ReminderController(IReminderRepository& r):repo_(r){} std::vector<ReminderRecord> list(const std::string& u)const{return repo_.reminders(u);} std::vector<NotificationRecord> notifications(const std::string& u)const{return repo_.notifications(u);} bool add(const ReminderRecord&,std::string&); bool remove(const std::string&,const std::string&,std::string&); void processDue(const std::string&); void reschedule(const std::string& userId,const std::string& itemId,const std::string& at,const std::string& title); void removeForItem(const std::string& userId,const std::string& itemId); };
