#include "TaskCategory.h"
#include <utility>
TaskCategory::TaskCategory(std::string id,std::string user,std::string name):id_(std::move(id)),userId_(std::move(user)),name_(std::move(name)){}
