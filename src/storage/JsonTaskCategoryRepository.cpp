#include "JsonTaskCategoryRepository.h"
#include "JsonValue.h"
#include <fstream>
#include <stdexcept>
#include <system_error>
#include <cstring>
#include <cctype>
#include <iterator>
#include <algorithm>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
JsonTaskCategoryRepository::JsonTaskCategoryRepository(std::filesystem::path p):path_(std::move(p)){
 if(!path_.parent_path().empty())std::filesystem::create_directories(path_.parent_path());
 if(!std::filesystem::exists(path_)){std::ofstream o(path_);o<<"[]\n";if(!o)throw std::runtime_error("Could not create task_categories.json");}
}
std::vector<TaskCategory> JsonTaskCategoryRepository::readAll()const{
 std::ifstream in(path_);if(!in)throw std::runtime_error("Could not open task_categories.json");
 std::string s((std::istreambuf_iterator<char>(in)),{});auto a=JsonValue::parse(s);if(!a.isArray())throw std::runtime_error("task_categories.json must contain an array");
 std::vector<TaskCategory> r;for(const auto& j:a.items())r.emplace_back(j.at("id").asString(),j.at("userId").asString(),j.at("name").asString());return r;
}
bool JsonTaskCategoryRepository::writeAll(const std::vector<TaskCategory>& v)const{
 JsonValue a=JsonValue::array();for(const auto& c:v){JsonValue j=JsonValue::object();j["id"]=c.getId();j["userId"]=c.getUserId();j["name"]=c.getName();a.items().push_back(j);}
 auto t=path_;t+=".tmp";{std::ofstream o(t,std::ios::trunc);if(!o)return false;o<<a.dump(4)<<'\n';if(!o)return false;}
 if(!MoveFileExW(t.c_str(),path_.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){std::error_code ec;std::filesystem::remove(t,ec);return false;}return true;
}
bool JsonTaskCategoryRepository::add(const TaskCategory& c){auto v=readAll();if(nameExists(c.getUserId(),c.getName()))return false;v.push_back(c);return writeAll(v);}
bool JsonTaskCategoryRepository::update(const TaskCategory& c){auto v=readAll();for(auto& x:v)if(x.getId()==c.getId()&&x.getUserId()==c.getUserId()){if(nameExists(c.getUserId(),c.getName(),c.getId()))return false;x.rename(c.getName());return writeAll(v);}return false;}
bool JsonTaskCategoryRepository::remove(const std::string& id,const std::string& user){auto v=readAll();auto n=v.size();v.erase(std::remove_if(v.begin(),v.end(),[&](const auto& c){return c.getId()==id&&c.getUserId()==user;}),v.end());return n!=v.size()&&writeAll(v);}
std::vector<TaskCategory> JsonTaskCategoryRepository::findByUser(const std::string& u)const{std::vector<TaskCategory> r;for(auto& c:readAll())if(c.getUserId()==u)r.push_back(c);return r;}
bool JsonTaskCategoryRepository::nameExists(const std::string& u,const std::string& n,const std::string& except)const{
 auto lower=[](std::string v){for(char& c:v)c=static_cast<char>(std::tolower(static_cast<unsigned char>(c)));return v;};
 for(const auto& c:readAll())if(c.getUserId()==u&&c.getId()!=except&&lower(c.getName())==lower(n))return true;
 return false;
}
