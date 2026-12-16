#pragma once
#include "../models/Goal.h"
#include <string>
#include <optional>
#include <vector>
class IGoalRepository{
public:virtual ~IGoalRepository()=default;
 virtual bool add(const Goal&)=0;virtual bool update(const Goal&)=0;
 virtual bool remove(const std::string& id,const std::string& userId)=0;
 virtual std::vector<Goal> findByUser(const std::string& userId)const=0;
 virtual std::optional<Goal> findById(const std::string& id,const std::string& userId)const=0;
};
