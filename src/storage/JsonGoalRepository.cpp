#include "JsonGoalRepository.h"
#include "JsonValue.h"
#include <fstream>
#include <stdexcept>
#include <system_error>
#include <iterator>
#include <algorithm>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
namespace{
GoalStatus parseStatus(const std::string& s){return s=="Completed"?GoalStatus::Completed:s=="Archived"?GoalStatus::Archived:GoalStatus::Active;}
}
JsonGoalRepository::JsonGoalRepository(std::filesystem::path p):path_(std::move(p)){
 if(!path_.parent_path().empty())std::filesystem::create_directories(path_.parent_path());
 if(!std::filesystem::exists(path_)){std::ofstream o(path_);o<<"[]\n";if(!o)throw std::runtime_error("Could not create goals.json");}
}
std::vector<Goal> JsonGoalRepository::readAll()const{
 std::ifstream in(path_);if(!in)throw std::runtime_error("Could not open goals.json");
 std::string s((std::istreambuf_iterator<char>(in)),{});auto a=JsonValue::parse(s);if(!a.isArray())throw std::runtime_error("goals.json must contain an array");
 std::vector<Goal> r;for(const auto& j:a.items()){std::vector<std::string> ids;for(const auto& id:j.at("taskIds").items())ids.push_back(id.asString());r.emplace_back(j.at("id").asString(),j.at("userId").asString(),j.at("title").asString(),j.at("description").asString(),j.at("targetDate").asString(),parseStatus(j.at("status").asString()),ids);}return r;
}
bool JsonGoalRepository::writeAll(const std::vector<Goal>& v)const{
 JsonValue a=JsonValue::array();for(const auto& g:v){JsonValue j=JsonValue::object();j["id"]=g.getId();j["userId"]=g.getUserId();j["title"]=g.getTitle();j["description"]=g.getDescription();j["targetDate"]=g.getTargetDate();j["status"]=toString(g.getStatus());JsonValue ids=JsonValue::array();for(const auto& id:g.getTaskIds())ids.items().emplace_back(id);j["taskIds"]=ids;a.items().push_back(j);}
 auto t=path_;t+=".tmp";{std::ofstream o(t,std::ios::trunc);if(!o)return false;o<<a.dump(4)<<'\n';if(!o)return false;}
 if(!MoveFileExW(t.c_str(),path_.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){std::error_code ec;std::filesystem::remove(t,ec);return false;}return true;
}
bool JsonGoalRepository::add(const Goal& g){auto v=readAll();for(const auto& x:v)if(x.getId()==g.getId())return false;v.push_back(g);return writeAll(v);}
bool JsonGoalRepository::update(const Goal& g){auto v=readAll();for(auto& x:v)if(x.getId()==g.getId()&&x.getUserId()==g.getUserId()){x=g;return writeAll(v);}return false;}
bool JsonGoalRepository::remove(const std::string& id,const std::string& user){auto v=readAll();auto n=v.size();v.erase(std::remove_if(v.begin(),v.end(),[&](const Goal& g){return g.getId()==id&&g.getUserId()==user;}),v.end());return n!=v.size()&&writeAll(v);}
std::vector<Goal> JsonGoalRepository::findByUser(const std::string& u)const{std::vector<Goal> r;for(auto& g:readAll())if(g.getUserId()==u)r.push_back(g);return r;}
std::optional<Goal> JsonGoalRepository::findById(const std::string& id,const std::string& u)const{for(auto& g:readAll())if(g.getId()==id&&g.getUserId()==u)return g;return std::nullopt;}
