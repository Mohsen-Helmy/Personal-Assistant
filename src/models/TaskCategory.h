#pragma once
#include <string>
class TaskCategory {
    std::string id_,userId_,name_;
public:
    TaskCategory(std::string id,std::string user,std::string name);
    const std::string& getId()const{return id_;} const std::string& getUserId()const{return userId_;}
    const std::string& getName()const{return name_;} void rename(const std::string& name){name_=name;}
};
