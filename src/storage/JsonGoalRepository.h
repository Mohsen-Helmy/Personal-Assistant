#pragma once
#include "IGoalRepository.h"
#include <filesystem>
class JsonGoalRepository final:public IGoalRepository{
 std::filesystem::path path_;std::vector<Goal> readAll()const;bool writeAll(const std::vector<Goal>&)const;
public:explicit JsonGoalRepository(std::filesystem::path);
 bool add(const Goal&)override;bool update(const Goal&)override;bool remove(const std::string&,const std::string&)override;
 std::vector<Goal> findByUser(const std::string&)const override;std::optional<Goal> findById(const std::string&,const std::string&)const override;
};
