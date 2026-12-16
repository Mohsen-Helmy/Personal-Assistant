#include "JsonUserRepository.h"
#include "JsonValue.h"
#include "../util/Validation.h"
#include <fstream>
#include <iterator>
#include <stdexcept>
#include <utility>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>

namespace {
JsonValue toJson(const User& u){JsonValue j=JsonValue::object();j["userId"]=u.getId();j["fullName"]=u.getFullName();j["email"]=u.getEmail();j["passwordHash"]=u.getPasswordHash();j["currency"]=u.getCurrency();return j;}
User fromJson(const JsonValue& j){return User(j.at("userId").asString(),j.at("fullName").asString(),j.at("email").asString(),j.at("passwordHash").asString(),j.contains("currency")?j.at("currency").asString():"EGP");}
}
JsonUserRepository::JsonUserRepository(std::filesystem::path path):filePath_(std::move(path)){
 if(!filePath_.parent_path().empty())std::filesystem::create_directories(filePath_.parent_path());
 if(!std::filesystem::exists(filePath_)){std::ofstream out(filePath_);out<<"[]\n";if(!out)throw std::runtime_error("Could not create users.json");}
}
std::vector<User> JsonUserRepository::readAll()const{
 std::ifstream in(filePath_);if(!in)throw std::runtime_error("Could not open data/users.json");
 std::string contents((std::istreambuf_iterator<char>(in)),std::istreambuf_iterator<char>());
 JsonValue root=JsonValue::parse(contents);if(!root.isArray())throw std::runtime_error("users.json must contain a JSON array");
 std::vector<User> users;for(const auto& item:root.items())users.push_back(fromJson(item));return users;
}
bool JsonUserRepository::writeAll(const std::vector<User>& users)const{
 JsonValue root=JsonValue::array();for(const auto& u:users)root.items().push_back(toJson(u));
 auto temp=filePath_;temp+=".tmp";{std::ofstream out(temp,std::ios::trunc);if(!out)return false;out<<root.dump(4)<<'\n';if(!out)return false;}
 const BOOL replaced=MoveFileExW(temp.c_str(),filePath_.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH);
 if(!replaced){std::error_code ec;std::filesystem::remove(temp,ec);return false;}
 return true;
}
bool JsonUserRepository::add(const User& user){auto users=readAll();for(const auto& u:users)if(validation::normalizeEmail(u.getEmail())==validation::normalizeEmail(user.getEmail()))return false;users.push_back(user);return writeAll(users);}
std::optional<User> JsonUserRepository::findByEmail(const std::string& email)const{for(const auto& u:readAll())if(validation::normalizeEmail(u.getEmail())==validation::normalizeEmail(email))return u;return std::nullopt;}
std::optional<User> JsonUserRepository::findById(const std::string& id)const{for(const auto& u:readAll())if(u.getId()==id)return u;return std::nullopt;}
bool JsonUserRepository::update(const User& user){auto users=readAll();for(auto& u:users)if(u.getId()==user.getId()){u=user;return writeAll(users);}return false;}
std::vector<User> JsonUserRepository::findAll()const{return readAll();}
