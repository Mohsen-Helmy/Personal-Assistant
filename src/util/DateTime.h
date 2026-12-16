#pragma once
#include <string>
#include <ctime>
namespace date_time {
bool validDate(const std::string& value);
bool validTime(const std::string& value);
std::string today();
std::string nowTime();
std::string addDays(const std::string& date,int days);
bool isPast(const std::string& date, const std::string& time = "");
}
