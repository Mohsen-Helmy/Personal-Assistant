#pragma once
#include "../storage/IGoalRepository.h"
#include "../storage/IScheduleRepository.h"
#include "../models/Task.h"
#include <string>
#include <vector>
class GoalController{
 IGoalRepository& goals_;IScheduleRepository& items_;
 std::vector<std::string> completedTaskIds(const std::string& userId)const;
 void refresh(Goal& goal)const;
public:
 GoalController(IGoalRepository&,IScheduleRepository&);
 std::vector<Goal> list(const std::string& userId);
 bool add(const Goal&,std::string& message);
 bool update(const Goal&,std::string& message);
 bool linkTask(const std::string& goalId,const std::string& taskId,const std::string& userId,std::string& message);
 bool unlinkTask(const std::string& goalId,const std::string& taskId,const std::string& userId,std::string& message);
 bool archive(const std::string& goalId,const std::string& userId,std::string& message);
 bool deleteGoal(const std::string& goalId,const std::string& userId,std::string& message);
 bool removeTaskAndUnlink(const std::string& taskId,const std::string& userId,std::string& message);
 double progress(const Goal& goal)const;
};
