#include "DateTime.h"
#include <iomanip>
#include <sstream>
#include <cstdio>
namespace {
bool digits(const std::string& s, size_t a, size_t b) {
    for (size_t i=a; i<b; ++i) if (s[i]<'0' || s[i]>'9') return false;
    return true;
}
}
bool date_time::validDate(const std::string& v) {
    if (v.size()!=10 || v[4]!='-' || v[7]!='-' || !digits(v,0,4) || !digits(v,5,7) || !digits(v,8,10)) return false;
    int y=std::stoi(v.substr(0,4)), m=std::stoi(v.substr(5,2)), d=std::stoi(v.substr(8,2));
    if (y<2000 || m<1 || m>12) return false;
    static const int days[]={31,28,31,30,31,30,31,31,30,31,30,31};
    int max=days[m-1];
    if (m==2 && ((y%4==0 && y%100!=0)||y%400==0)) max=29;
    return d>=1 && d<=max;
}
bool date_time::validTime(const std::string& v) {
    if (v.size()!=5 || v[2]!=':' || !digits(v,0,2) || !digits(v,3,5)) return false;
    int h=std::stoi(v.substr(0,2)), m=std::stoi(v.substr(3,2));
    return h>=0 && h<=23 && m>=0 && m<=59;
}
std::string date_time::today() {
    std::time_t t=std::time(nullptr); std::tm tm{};
    localtime_s(&tm,&t); std::ostringstream s; s<<std::put_time(&tm,"%Y-%m-%d"); return s.str();
}
std::string date_time::nowTime() {
    std::time_t t=std::time(nullptr); std::tm tm{};
    localtime_s(&tm,&t); std::ostringstream s; s<<std::put_time(&tm,"%H:%M"); return s.str();
}
std::string date_time::addDays(const std::string& date,int days) {
    int y=std::stoi(date.substr(0,4)),m=std::stoi(date.substr(5,2)),d=std::stoi(date.substr(8,2));
    std::tm tm{};tm.tm_year=y-1900;tm.tm_mon=m-1;tm.tm_mday=d+days;tm.tm_hour=12;
    std::mktime(&tm);std::ostringstream s;s<<std::put_time(&tm,"%Y-%m-%d");return s.str();
}
bool date_time::isPast(const std::string& date,const std::string& time) {
    const auto d=today();
    if (date<d) return true;
    if (date>d) return false;
    return time.empty() ? false : time<=nowTime();
}
