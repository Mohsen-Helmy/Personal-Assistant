#include "ReminderController.h"
#include <ctime>
#include <sstream>
#include <iomanip>
#include <cstdlib>
namespace { std::time_t parse(const std::string& s){std::tm t{};t.tm_isdst=-1;std::istringstream in(s);in>>std::get_time(&t,"%Y-%m-%d %H:%M");if(in.fail())return 0;return std::mktime(&t);} std::string nowText(){std::time_t n=std::time(nullptr);std::tm t{};localtime_s(&t,&n);std::ostringstream o;o<<std::put_time(&t,"%Y-%m-%d %H:%M");return o.str();} }
bool ReminderController::add(const ReminderRecord& x,std::string& m){if(x.leadTime!="At time"&&x.leadTime!="1 hour"&&x.leadTime!="1 day"&&x.leadTime!="1 week"){m="Invalid reminder lead time.";return false;}if(repo_.saveReminder(x)){m="Reminder saved.";return true;}m="Could not save reminder.";return false;}
bool ReminderController::remove(const std::string& id,const std::string& u,std::string& m){std::lock_guard<std::mutex> lock(mutex_);if(repo_.deleteReminder(id,u)){m="Reminder deleted.";return true;}m="Reminder not found.";return false;}
void ReminderController::processDue(const std::string& u){std::lock_guard<std::mutex> lock(mutex_);auto all=repo_.reminders(u);const auto now=std::time(nullptr);for(auto& r:all){if(r.delivered)continue;std::time_t due=parse(r.scheduledAt);if(!due)continue;int offset=r.leadTime=="1 hour"?3600:r.leadTime=="1 day"?86400:r.leadTime=="1 week"?604800:0;if(now>=due-offset){NotificationRecord n{r.id+"_"+r.scheduledAt+"_notification",u,r.id,r.title,"Reminder: "+r.title,nowText(),false};repo_.saveNotification(n);r.delivered=true;repo_.saveReminder(r);}}}
void ReminderController::reschedule(const std::string& u,const std::string& itemId,const std::string& at,const std::string& title){std::lock_guard<std::mutex> lock(mutex_);for(auto r:repo_.reminders(u)){if(r.itemId!=itemId||(r.scheduledAt==at&&r.title==title))continue;if(r.scheduledAt!=at)r.delivered=false;r.scheduledAt=at;r.title=title;repo_.saveReminder(r);}}
void ReminderController::removeForItem(const std::string& u,const std::string& itemId){std::lock_guard<std::mutex> lock(mutex_);for(const auto& r:repo_.reminders(u))if(r.itemId==itemId)repo_.deleteReminder(r.id,u);}
