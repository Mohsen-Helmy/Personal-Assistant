#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "JsonReminderRepository.h"
#include "JsonValue.h"
#include <fstream>
#include <iterator>
#include <algorithm>
#include <stdexcept>
#include <windows.h>
namespace { std::string v(const JsonValue& j,const char* k){return j.contains(k)?j.at(k).asString():"";} JsonValue toJson(const ReminderRecord& x){JsonValue j=JsonValue::object();j["id"]=x.id;j["userId"]=x.userId;j["itemId"]=x.itemId;j["itemType"]=x.itemType;j["leadTime"]=x.leadTime;j["scheduledAt"]=x.scheduledAt;j["title"]=x.title;j["delivered"]=x.delivered?"1":"0";return j;} JsonValue toJson(const NotificationRecord& x){JsonValue j=JsonValue::object();j["id"]=x.id;j["userId"]=x.userId;j["reminderId"]=x.reminderId;j["title"]=x.title;j["message"]=x.message;j["createdAt"]=x.createdAt;j["read"]=x.read?"1":"0";return j;} }
JsonReminderRepository::JsonReminderRepository(std::filesystem::path p):path_(std::move(p)){if(!path_.parent_path().empty())std::filesystem::create_directories(path_.parent_path());if(!std::filesystem::exists(path_)){std::ofstream o(path_);o<<"{\"reminders\":[],\"notifications\":[]}\n";}load();}
void JsonReminderRepository::load(){std::ifstream in(path_);if(!in)throw std::runtime_error("Could not open reminders.json");std::string s((std::istreambuf_iterator<char>(in)),{});auto j=JsonValue::parse(s);reminders_.clear();notifications_.clear();for(auto& x:j.at("reminders").items())reminders_.push_back({v(x,"id"),v(x,"userId"),v(x,"itemId"),v(x,"itemType"),v(x,"leadTime"),v(x,"scheduledAt"),v(x,"title"),v(x,"delivered")=="1"});for(auto& x:j.at("notifications").items())notifications_.push_back({v(x,"id"),v(x,"userId"),v(x,"reminderId"),v(x,"title"),v(x,"message"),v(x,"createdAt"),v(x,"read")=="1"});}
bool JsonReminderRepository::flush()const{JsonValue j=JsonValue::object(),a=JsonValue::array(),b=JsonValue::array();for(auto& x:reminders_)a.items().push_back(toJson(x));for(auto& x:notifications_)b.items().push_back(toJson(x));j["reminders"]=a;j["notifications"]=b;auto t=path_;t+=".tmp";{std::ofstream o(t,std::ios::trunc);if(!o)return false;o<<j.dump(4)<<'\n';if(!o)return false;}if(!MoveFileExW(t.c_str(),path_.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){std::error_code ec;std::filesystem::remove(t,ec);return false;}return true;}
std::vector<ReminderRecord> JsonReminderRepository::reminders(const std::string& u)const{std::lock_guard<std::mutex> lock(mutex_);std::vector<ReminderRecord> r;for(auto& x:reminders_)if(x.userId==u)r.push_back(x);return r;}
bool JsonReminderRepository::saveReminder(const ReminderRecord& x){std::lock_guard<std::mutex> lock(mutex_);auto i=std::find_if(reminders_.begin(),reminders_.end(),[&](auto& a){return a.id==x.id&&a.userId==x.userId;});if(i==reminders_.end())reminders_.push_back(x);else *i=x;return flush();}
bool JsonReminderRepository::deleteReminder(const std::string& id,const std::string& u){std::lock_guard<std::mutex> lock(mutex_);auto n=reminders_.size();reminders_.erase(std::remove_if(reminders_.begin(),reminders_.end(),[&](auto& x){return x.id==id&&x.userId==u;}),reminders_.end());return n!=reminders_.size()&&flush();}
std::vector<NotificationRecord> JsonReminderRepository::notifications(const std::string& u)const{std::lock_guard<std::mutex> lock(mutex_);std::vector<NotificationRecord> r;for(auto& x:notifications_)if(x.userId==u)r.push_back(x);return r;}
bool JsonReminderRepository::saveNotification(const NotificationRecord& x){std::lock_guard<std::mutex> lock(mutex_);auto i=std::find_if(notifications_.begin(),notifications_.end(),[&](auto& a){return a.id==x.id&&a.userId==x.userId;});if(i==notifications_.end())notifications_.push_back(x);else *i=x;return flush();}
