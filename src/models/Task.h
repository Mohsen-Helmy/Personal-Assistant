#pragma once
#include "ScheduledItems.h"
#include <optional>
enum class TaskPriority { High, Medium, Low };
enum class TaskStatus { Pending, InProgress, Completed, Overdue };
class Task final : public ScheduledItems {
    std::optional<std::string> dueTime_;
    TaskPriority priority_;
    TaskStatus status_;
    std::string categoryId_;
public:
    Task(std::string id,std::string userId,std::string title,std::string description,std::string dueDate,
         std::optional<std::string> dueTime,TaskPriority priority,TaskStatus status=TaskStatus::Pending,std::string categoryId="");
    std::string kind()const override{return "Task";}
    std::shared_ptr<ScheduledItems> clone()const override{return std::make_shared<Task>(*this);}
    const std::optional<std::string>& getDueTime()const{return dueTime_;}
    TaskPriority getPriority()const{return priority_;} TaskStatus getStatus()const{return status_;}
    const std::string& getCategoryId()const{return categoryId_;}
    void updateTask(const std::string& title,const std::string& desc,const std::string& date,
                    std::optional<std::string> time,TaskPriority priority,const std::string& category);
    bool setStatus(TaskStatus status);
    bool refreshOverdue(const std::string& today,const std::string& now);
};
std::string toString(TaskPriority value);
std::string toString(TaskStatus value);
