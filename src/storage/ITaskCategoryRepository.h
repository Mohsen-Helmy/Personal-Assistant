#pragma once
#include "../models/TaskCategory.h"
#include <string>
#include <vector>
class ITaskCategoryRepository {
public:
 virtual ~ITaskCategoryRepository()=default;
 virtual bool add(const TaskCategory&)=0;
 virtual bool update(const TaskCategory&)=0;
 virtual bool remove(const std::string& id,const std::string& userId)=0;
 virtual std::vector<TaskCategory> findByUser(const std::string& userId)const=0;
 virtual bool nameExists(const std::string& userId,const std::string& name,const std::string& exceptId="")const=0;
};
