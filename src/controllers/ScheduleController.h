#pragma once
#include "../storage/IScheduleRepository.h"
#include "../storage/ITaskCategoryRepository.h"
#include "../models/Task.h"
#include "../models/Appointment.h"
#include "../models/Event.h"
#include <string>
#include <vector>
class ScheduleController{
 IScheduleRepository& items_;ITaskCategoryRepository& categories_;
public:
 ScheduleController(IScheduleRepository&,ITaskCategoryRepository&);
 std::vector<std::shared_ptr<ScheduledItems>> list(const std::string& userId);
 std::vector<std::shared_ptr<ScheduledItems>> findTasks(const std::string& userId,const std::string& status="",const std::string& priority="",const std::string& categoryId="");
 std::vector<std::string> appointmentConflicts(const std::string& userId,const std::string& date,const std::string& start,const std::string& end,const std::string& excludeId="")const;
 std::vector<std::string> taskConflicts(const std::string& userId,const std::string& date,const std::string& time)const;
 bool addAppointment(const Appointment&,std::string& message);
 bool updateAppointment(const Appointment&,std::string& message);
 bool addTask(const Task&,std::string& message);
 bool updateTask(const Task&,std::string& message);
 bool updateTaskStatus(const std::string& id,const std::string& userId,TaskStatus status,std::string& message);
 bool addEvent(const Event&,std::string& message);
 bool updateEvent(const Event&,std::string& message);
 bool deleteItem(const std::string& id,const std::string& userId,std::string& message);
 bool addCategory(const TaskCategory&,std::string& message);
 bool renameCategory(const TaskCategory&,std::string& message);
 bool deleteCategory(const std::string& id,const std::string& userId,std::string& message);
 std::vector<TaskCategory> categories(const std::string& userId)const;
};
