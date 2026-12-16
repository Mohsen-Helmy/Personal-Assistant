#pragma once
#include <string>
#include <vector>
enum class GoalStatus { Active, Completed, Archived };
class Goal {
 std::string id_,userId_,title_,description_,targetDate_;GoalStatus status_;std::vector<std::string> taskIds_;
public:
 Goal(std::string id,std::string user,std::string title,std::string description,std::string targetDate,GoalStatus status=GoalStatus::Active,std::vector<std::string> taskIds={});
 const std::string& getId()const{return id_;}const std::string& getUserId()const{return userId_;}
 const std::string& getTitle()const{return title_;}const std::string& getDescription()const{return description_;}
 const std::string& getTargetDate()const{return targetDate_;}GoalStatus getStatus()const{return status_;}
 const std::vector<std::string>& getTaskIds()const{return taskIds_;}
 void update(const std::string& title,const std::string& desc,const std::string& targetDate);
 bool linkTask(const std::string& taskId);bool unlinkTask(const std::string& taskId);
 void removeTaskReference(const std::string& taskId);
 void setStatus(GoalStatus status){status_=status;}
 void refreshProgress(const std::vector<std::string>& completedTaskIds);
 double calculateProgress(const std::vector<std::string>& completedTaskIds)const;
};
std::string toString(GoalStatus value);
