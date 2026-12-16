#include "ScheduleController.h"
#include "../util/DateTime.h"
#include <algorithm>
#include <cctype>
ScheduleController::ScheduleController(IScheduleRepository& i,ITaskCategoryRepository& c):items_(i),categories_(c){}
std::vector<std::shared_ptr<ScheduledItems>> ScheduleController::list(const std::string& u){
 auto all=items_.findByUser(u);const auto d=date_time::today(),t=date_time::nowTime();
 for(auto& p:all)if(auto task=std::dynamic_pointer_cast<Task>(p))if(task->refreshOverdue(d,t))items_.update(*task);
 all=items_.findByUser(u);
 auto timeKey=[](const std::shared_ptr<ScheduledItems>& item){
  if(auto a=std::dynamic_pointer_cast<Appointment>(item))return a->getStartTime();
  if(auto e=std::dynamic_pointer_cast<Event>(item))return e->getTime();
  if(auto t=std::dynamic_pointer_cast<Task>(item))return t->getDueTime().value_or("99:99");
  return std::string("99:99");
 };
 std::sort(all.begin(),all.end(),[&](const auto& a,const auto& b){if(a->getDate()!=b->getDate())return a->getDate()<b->getDate();const auto ta=timeKey(a),tb=timeKey(b);if(ta!=tb)return ta<tb;return a->getTitle()<b->getTitle();});return all;
}
std::vector<std::shared_ptr<ScheduledItems>> ScheduleController::findTasks(const std::string& u,const std::string& status,const std::string& priority,const std::string& category){
 auto all=list(u);std::vector<std::shared_ptr<ScheduledItems>> out;
 for(auto& p:all)if(auto t=std::dynamic_pointer_cast<Task>(p)){
  if(!status.empty()&&toString(t->getStatus())!=status)continue;
  if(!priority.empty()&&toString(t->getPriority())!=priority)continue;
  if(!category.empty()&&t->getCategoryId()!=category)continue;
  out.push_back(p);
 }return out;
}
std::vector<std::string> ScheduleController::appointmentConflicts(const std::string& u,const std::string& date,const std::string& start,const std::string& end,const std::string& exclude)const{
 std::vector<std::string> out;for(const auto& p:items_.findByUser(u))if(auto a=std::dynamic_pointer_cast<Appointment>(p)){
  if(a->getId()!=exclude&&a->getDate()==date&&start<a->getEndTime()&&a->getStartTime()<end)out.push_back(a->getTitle()+" ("+a->getStartTime()+"-"+a->getEndTime()+")");
 }else if(auto t=std::dynamic_pointer_cast<Task>(p)){const auto due=t->getDueTime();if(due&&t->getStatus()!=TaskStatus::Completed&&t->getDate()==date&&start<=*due&&*due<end)out.push_back("Task: "+t->getTitle()+" ("+*due+")");}return out;
}
std::vector<std::string> ScheduleController::taskConflicts(const std::string& u,const std::string& date,const std::string& time)const{
 std::vector<std::string> out;if(time.empty())return out;
 for(const auto& p:items_.findByUser(u))if(auto a=std::dynamic_pointer_cast<Appointment>(p))
  if(a->getDate()==date&&a->getStartTime()<=time&&time<a->getEndTime())out.push_back(a->getTitle()+" ("+a->getStartTime()+"-"+a->getEndTime()+")");
 return out;
}
bool ScheduleController::addAppointment(const Appointment& a,std::string& m){if(!date_time::validDate(a.getDate())||!date_time::validTime(a.getStartTime())||!date_time::validTime(a.getEndTime())||a.getEndTime()<=a.getStartTime()){m="Invalid appointment date or time range.";return false;}if(!items_.add(a)){m="Could not save appointment.";return false;}m="Appointment saved.";return true;}
bool ScheduleController::updateAppointment(const Appointment& a,std::string& m){if(!date_time::validDate(a.getDate())||!date_time::validTime(a.getStartTime())||!date_time::validTime(a.getEndTime())||a.getEndTime()<=a.getStartTime()){m="Invalid appointment date or time range.";return false;}if(!items_.update(a)){m="Could not update appointment.";return false;}m="Appointment updated.";return true;}
bool ScheduleController::addTask(const Task& t,std::string& m){if(!date_time::validDate(t.getDate())||(t.getDueTime()&&!date_time::validTime(*t.getDueTime()))){m="Invalid task due date or time.";return false;}if(!t.getCategoryId().empty()){bool found=false;for(const auto& c:categories_.findByUser(t.getUserId()))if(c.getId()==t.getCategoryId())found=true;if(!found){m="Selected task category was not found.";return false;}}if(!items_.add(t)){m="Could not save task.";return false;}m="Task saved.";return true;}
bool ScheduleController::updateTask(const Task& t,std::string& m){if(!date_time::validDate(t.getDate())||(t.getDueTime()&&!date_time::validTime(*t.getDueTime()))){m="Invalid task due date or time.";return false;}if(!t.getCategoryId().empty()){bool found=false;for(const auto& c:categories_.findByUser(t.getUserId()))if(c.getId()==t.getCategoryId())found=true;if(!found){m="Selected task category was not found.";return false;}}if(!items_.update(t)){m="Could not update task.";return false;}m="Task updated.";return true;}
bool ScheduleController::updateTaskStatus(const std::string& id,const std::string& user,TaskStatus status,std::string& m){
 auto p=items_.findById(id,user);auto t=std::dynamic_pointer_cast<Task>(p);if(!t){m="Task not found.";return false;}
 if(status==TaskStatus::Overdue){m="Overdue is assigned automatically.";return false;}
 t->setStatus(status);if(!items_.update(*t)){m="Could not update task status.";return false;}m="Task status updated.";return true;
}
bool ScheduleController::addEvent(const Event& e,std::string& m){if(!date_time::validDate(e.getDate())||!date_time::validTime(e.getTime())){m="Invalid event date or time.";return false;}if(!items_.add(e)){m="Could not save event.";return false;}m="Event saved.";return true;}
bool ScheduleController::updateEvent(const Event& e,std::string& m){if(!date_time::validDate(e.getDate())||!date_time::validTime(e.getTime())){m="Invalid event date or time.";return false;}if(!items_.update(e)){m="Could not update event.";return false;}m="Event updated.";return true;}
bool ScheduleController::deleteItem(const std::string& id,const std::string& u,std::string& m){auto p=items_.findById(id,u);if(!p){m="Item not found.";return false;}if(!items_.remove(id,u)){m="Could not delete item.";return false;}m="Item deleted.";return true;}
bool ScheduleController::addCategory(const TaskCategory& c,std::string& m){if(c.getName().empty()){m="Category name is required.";return false;}if(!categories_.add(c)){m="Category already exists or could not be saved.";return false;}m="Category added.";return true;}
bool ScheduleController::renameCategory(const TaskCategory& c,std::string& m){if(c.getName().empty()){m="Category name is required.";return false;}if(!categories_.update(c)){m="Category already exists or could not be updated.";return false;}m="Category renamed.";return true;}
bool ScheduleController::deleteCategory(const std::string& id,const std::string& u,std::string& m){for(const auto& p:items_.findByUser(u))if(auto t=std::dynamic_pointer_cast<Task>(p))if(t->getCategoryId()==id){m="This category is used by a task. Reassign the task first.";return false;}if(!categories_.remove(id,u)){m="Category not found or could not be deleted.";return false;}m="Category deleted.";return true;}
std::vector<TaskCategory> ScheduleController::categories(const std::string& u)const{return categories_.findByUser(u);}
