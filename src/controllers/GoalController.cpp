#include "GoalController.h"
#include "../util/DateTime.h"
GoalController::GoalController(IGoalRepository& g,IScheduleRepository& i):goals_(g),items_(i){}
std::vector<std::string> GoalController::completedTaskIds(const std::string& u)const{
 std::vector<std::string> ids;for(const auto& p:items_.findByUser(u))if(auto t=std::dynamic_pointer_cast<Task>(p))if(t->getStatus()==TaskStatus::Completed)ids.push_back(t->getId());return ids;
}
void GoalController::refresh(Goal& g)const{g.refreshProgress(completedTaskIds(g.getUserId()));}
std::vector<Goal> GoalController::list(const std::string& u){
 auto v=goals_.findByUser(u);for(auto& g:v){refresh(g);goals_.update(g);}return goals_.findByUser(u);
}
bool GoalController::add(const Goal& g,std::string& m){if(g.getTitle().empty()||!date_time::validDate(g.getTargetDate())){m="Goal title and a valid target date are required.";return false;}if(!goals_.add(g)){m="Could not save goal.";return false;}m="Goal created.";return true;}
bool GoalController::update(const Goal& g,std::string& m){if(g.getTitle().empty()||!date_time::validDate(g.getTargetDate())){m="Goal title and a valid target date are required.";return false;}if(!goals_.update(g)){m="Could not update goal.";return false;}m="Goal updated.";return true;}
bool GoalController::linkTask(const std::string& gid,const std::string& tid,const std::string& u,std::string& m){
 auto g=goals_.findById(gid,u);auto p=items_.findById(tid,u);auto t=std::dynamic_pointer_cast<Task>(p);
 if(!g){m="Goal not found.";return false;}if(!t){m="Task not found for this account.";return false;}
 if(g->getStatus()!=GoalStatus::Active){m="Only active goals can be changed.";return false;}
 if(!g->linkTask(tid)){m="Task is already linked to this goal.";return false;}refresh(*g);
 if(!goals_.update(*g)){m="Could not save the task link.";return false;}m="Task linked to goal.";return true;
}
bool GoalController::unlinkTask(const std::string& gid,const std::string& tid,const std::string& u,std::string& m){
 auto g=goals_.findById(gid,u);if(!g){m="Goal not found.";return false;}if(!g->unlinkTask(tid)){m="Task is not linked to this goal.";return false;}refresh(*g);
 if(!goals_.update(*g)){m="Could not update goal.";return false;}m="Task unlinked.";return true;
}
bool GoalController::archive(const std::string& id,const std::string& u,std::string& m){auto g=goals_.findById(id,u);if(!g){m="Goal not found.";return false;}g->setStatus(GoalStatus::Archived);if(!goals_.update(*g)){m="Could not archive goal.";return false;}m="Goal archived.";return true;}
bool GoalController::deleteGoal(const std::string& id,const std::string& u,std::string& m){
 auto g=goals_.findById(id,u);if(!g){m="Goal not found.";return false;}
 if(!goals_.remove(id,u)){m="Could not delete goal.";return false;}
 for(const auto& tid:g->getTaskIds()){items_.remove(tid,u);for(auto other:goals_.findByUser(u))if(other.unlinkTask(tid)){refresh(other);goals_.update(other);}}
 m="Goal and its linked tasks deleted.";return true;
}
bool GoalController::removeTaskAndUnlink(const std::string& id,const std::string& u,std::string& m){
 auto existing=std::dynamic_pointer_cast<Task>(items_.findById(id,u));
 if(!existing){m="Task not found for this account.";return false;}
 if(!items_.remove(id,u)){m="Task could not be deleted.";return false;}
 for(auto g:goals_.findByUser(u))if(g.unlinkTask(id)){refresh(g);goals_.update(g);}
 m="Task deleted and goal links updated.";return true;
}
double GoalController::progress(const Goal& g)const{return g.calculateProgress(completedTaskIds(g.getUserId()));}
