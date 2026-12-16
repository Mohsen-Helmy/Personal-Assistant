#include "JsonScheduleRepository.h"
#include "JsonValue.h"
#include "../models/Task.h"
#include "../models/Appointment.h"
#include "../models/Event.h"
#include <fstream>
#include <algorithm>
#include <system_error>
#include <iterator>
#include <stdexcept>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
namespace {
std::string field(const JsonValue& j,const std::string& k){return j.contains(k)?j.at(k).asString():"";}
JsonValue encode(const ScheduledItems& x){
 JsonValue j=JsonValue::object();j["id"]=x.getId();j["userId"]=x.getUserId();j["title"]=x.getTitle();j["description"]=x.getDescription();j["date"]=x.getDate();j["kind"]=x.kind();
 if(auto p=dynamic_cast<const Task*>(&x)){j["dueTime"]=p->getDueTime().value_or("");j["priority"]=toString(p->getPriority());j["status"]=toString(p->getStatus());j["categoryId"]=p->getCategoryId();}
 else if(auto p=dynamic_cast<const Appointment*>(&x)){j["startTime"]=p->getStartTime();j["endTime"]=p->getEndTime();j["location"]=p->getLocation();}
 else if(auto p=dynamic_cast<const Event*>(&x)){j["eventType"]=toString(p->getEventType());j["time"]=p->getTime();j["location"]=p->getLocation();}
 return j;
}
TaskPriority priorityFrom(const std::string& s){return s=="High"?TaskPriority::High:s=="Low"?TaskPriority::Low:TaskPriority::Medium;}
TaskStatus statusFrom(const std::string& s){return s=="In Progress"?TaskStatus::InProgress:s=="Completed"?TaskStatus::Completed:s=="Overdue"?TaskStatus::Overdue:TaskStatus::Pending;}
EventType eventTypeFrom(const std::string& s){return s=="Professional"?EventType::Professional:s=="Academic"?EventType::Academic:EventType::Personal;}
std::shared_ptr<ScheduledItems> decode(const JsonValue& j){
 auto id=j.at("id").asString(),user=j.at("userId").asString(),title=j.at("title").asString(),desc=field(j,"description"),date=j.at("date").asString(),kind=j.at("kind").asString();
 if(kind=="Task"){auto time=field(j,"dueTime");return std::make_shared<Task>(id,user,title,desc,date,time.empty()?std::optional<std::string>{}:time,priorityFrom(field(j,"priority")),statusFrom(field(j,"status")),field(j,"categoryId"));}
 if(kind=="Appointment")return std::make_shared<Appointment>(id,user,title,desc,date,field(j,"startTime"),field(j,"endTime"),field(j,"location"));
 if(kind=="Event")return std::make_shared<Event>(id,user,title,desc,date,eventTypeFrom(field(j,"eventType")),field(j,"time"),field(j,"location"));
 throw std::runtime_error("Unknown schedule item type in schedule.json");
}
}
JsonScheduleRepository::JsonScheduleRepository(std::filesystem::path p):path_(std::move(p)){
 if(!path_.parent_path().empty())std::filesystem::create_directories(path_.parent_path());
 if(!std::filesystem::exists(path_)){std::ofstream out(path_);out<<"[]\n";if(!out)throw std::runtime_error("Could not create schedule.json");}
}
std::vector<std::shared_ptr<ScheduledItems>> JsonScheduleRepository::readAll()const{
 std::ifstream in(path_);if(!in)throw std::runtime_error("Could not open schedule.json");
 std::string s((std::istreambuf_iterator<char>(in)),{});auto root=JsonValue::parse(s);if(!root.isArray())throw std::runtime_error("schedule.json must contain an array");
 std::vector<std::shared_ptr<ScheduledItems>> v;for(const auto& j:root.items())v.push_back(decode(j));return v;
}
bool JsonScheduleRepository::writeAll(const std::vector<std::shared_ptr<ScheduledItems>>& v)const{
 JsonValue a=JsonValue::array();for(const auto& x:v)a.items().push_back(encode(*x));
 auto tmp=path_;tmp+=".tmp";{std::ofstream o(tmp,std::ios::trunc);if(!o)return false;o<<a.dump(4)<<'\n';if(!o)return false;}
 if(!MoveFileExW(tmp.c_str(),path_.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){std::error_code ec;std::filesystem::remove(tmp,ec);return false;}return true;
}
bool JsonScheduleRepository::add(const ScheduledItems& x){auto v=readAll();for(const auto& p:v)if(p->getId()==x.getId())return false;v.push_back(x.clone());return writeAll(v);}
bool JsonScheduleRepository::update(const ScheduledItems& x){auto v=readAll();for(auto& p:v)if(p->getId()==x.getId()&&p->getUserId()==x.getUserId()){p=x.clone();return writeAll(v);}return false;}
bool JsonScheduleRepository::remove(const std::string& id,const std::string& user){auto v=readAll();auto n=v.size();v.erase(std::remove_if(v.begin(),v.end(),[&](const auto& p){return p->getId()==id&&p->getUserId()==user;}),v.end());return n!=v.size()&&writeAll(v);}
std::shared_ptr<ScheduledItems> JsonScheduleRepository::findById(const std::string& id,const std::string& user)const{for(auto& p:readAll())if(p->getId()==id&&p->getUserId()==user)return p;return nullptr;}
std::vector<std::shared_ptr<ScheduledItems>> JsonScheduleRepository::findByUser(const std::string& user)const{std::vector<std::shared_ptr<ScheduledItems>> r;for(auto& p:readAll())if(p->getUserId()==user)r.push_back(p);return r;}
