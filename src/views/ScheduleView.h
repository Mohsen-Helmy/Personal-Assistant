#pragma once
#include "../models/ScheduledItems.h"
#include "../models/TaskCategory.h"
#include <vector>
class ScheduleView{
public:
 void showItems(const std::vector<std::shared_ptr<ScheduledItems>>&)const;
 void showCategories(const std::vector<TaskCategory>&)const;
 void message(const std::string&)const;
};
