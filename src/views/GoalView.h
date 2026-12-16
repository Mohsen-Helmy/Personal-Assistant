#pragma once
#include "../models/Goal.h"
#include <vector>
class GoalView{public:void show(const std::vector<Goal>&,const std::vector<double>&)const;void message(const std::string&)const;};
