#include "Task.h"
#include <utility>
Task::Task(std::string id,std::string user,std::string title,std::string desc,std::string date,std::optional<std::string> time,TaskPriority p,TaskStatus s,std::string category)
:ScheduledItems(std::move(id),std::move(user),std::move(title),std::move(desc),std::move(date)),dueTime_(std::move(time)),priority_(p),status_(s),categoryId_(std::move(category)){}
void Task::updateTask(const std::string& t,const std::string& d,const std::string& date,std::optional<std::string> time,TaskPriority p,const std::string& c){updateCommon(t,d,date);dueTime_=std::move(time);priority_=p;categoryId_=c;}
bool Task::setStatus(TaskStatus s){if(s==TaskStatus::Overdue)return false;status_=s;return true;}
bool Task::refreshOverdue(const std::string& today,const std::string& now){
 if(status_==TaskStatus::Completed)return false;
 const bool passed=date_<today || (date_==today && (dueTime_?*dueTime_<=now:false));
 if(passed&&status_!=TaskStatus::Overdue){status_=TaskStatus::Overdue;return true;}
 if(!passed&&status_==TaskStatus::Overdue){status_=TaskStatus::Pending;return true;}
 return false;
}
std::string toString(TaskPriority v){switch(v){case TaskPriority::High:return "High";case TaskPriority::Medium:return "Medium";default:return "Low";}}
std::string toString(TaskStatus v){switch(v){case TaskStatus::InProgress:return "In Progress";case TaskStatus::Completed:return "Completed";case TaskStatus::Overdue:return "Overdue";default:return "Pending";}}
