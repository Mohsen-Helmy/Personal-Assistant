#include "ScheduledItems.h"
#include <utility>
ScheduledItems::ScheduledItems(std::string id,std::string user,std::string title,std::string desc,std::string date):id_(std::move(id)),userId_(std::move(user)),title_(std::move(title)),description_(std::move(desc)),date_(std::move(date)){}
const std::string& ScheduledItems::getId()const{return id_;}
const std::string& ScheduledItems::getUserId()const{return userId_;}
const std::string& ScheduledItems::getTitle()const{return title_;}
const std::string& ScheduledItems::getDescription()const{return description_;}
const std::string& ScheduledItems::getDate()const{return date_;}
void ScheduledItems::updateCommon(const std::string& t,const std::string& d,const std::string& date){title_=t;description_=d;date_=date;}
