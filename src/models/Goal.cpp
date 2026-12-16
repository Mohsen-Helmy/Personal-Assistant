#include "Goal.h"
#include <algorithm>
#include <utility>
Goal::Goal(std::string id,std::string user,std::string title,std::string desc,std::string date,GoalStatus status,std::vector<std::string> ids)
:id_(std::move(id)),userId_(std::move(user)),title_(std::move(title)),description_(std::move(desc)),targetDate_(std::move(date)),status_(status),taskIds_(std::move(ids)){}
void Goal::update(const std::string& t,const std::string& d,const std::string& date){title_=t;description_=d;targetDate_=date;}
bool Goal::linkTask(const std::string& id){if(std::find(taskIds_.begin(),taskIds_.end(),id)!=taskIds_.end())return false;taskIds_.push_back(id);return true;}
bool Goal::unlinkTask(const std::string& id){auto i=std::find(taskIds_.begin(),taskIds_.end(),id);if(i==taskIds_.end())return false;taskIds_.erase(i);return true;}
void Goal::removeTaskReference(const std::string& id){taskIds_.erase(std::remove(taskIds_.begin(),taskIds_.end(),id),taskIds_.end());}
double Goal::calculateProgress(const std::vector<std::string>& completed)const{
 if(taskIds_.empty())return 0.0;size_t count=0;for(const auto& id:taskIds_)if(std::find(completed.begin(),completed.end(),id)!=completed.end())++count;
 return 100.0*static_cast<double>(count)/static_cast<double>(taskIds_.size());
}
void Goal::refreshProgress(const std::vector<std::string>& completed){if(status_==GoalStatus::Archived)return;if(calculateProgress(completed)>=100.0)status_=GoalStatus::Completed;else if(status_==GoalStatus::Completed)status_=GoalStatus::Active;}
std::string toString(GoalStatus s){switch(s){case GoalStatus::Completed:return "Completed";case GoalStatus::Archived:return "Archived";default:return "Active";}}
