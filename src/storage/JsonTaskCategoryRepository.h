#pragma once
#include "ITaskCategoryRepository.h"
#include <filesystem>
class JsonTaskCategoryRepository final:public ITaskCategoryRepository{
 std::filesystem::path path_;std::vector<TaskCategory> readAll()const;bool writeAll(const std::vector<TaskCategory>&)const;
public:
 explicit JsonTaskCategoryRepository(std::filesystem::path);
 bool add(const TaskCategory&)override;bool update(const TaskCategory&)override;
 bool remove(const std::string&,const std::string&)override;
 std::vector<TaskCategory> findByUser(const std::string&)const override;
 bool nameExists(const std::string&,const std::string&,const std::string& exceptId="")const override;
};
