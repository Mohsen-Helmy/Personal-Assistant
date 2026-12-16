#include "Event.h"
#include <utility>
Event::Event(std::string id,std::string user,std::string title,std::string desc,std::string date,EventType type,std::string time,std::string loc)
:ScheduledItems(std::move(id),std::move(user),std::move(title),std::move(desc),std::move(date)),eventType_(type),time_(std::move(time)),location_(std::move(loc)){}
void Event::updateEvent(const std::string& t,const std::string& d,const std::string& date,EventType type,const std::string& time,const std::string& loc){updateCommon(t,d,date);eventType_=type;time_=time;location_=loc;}
std::string toString(EventType v){switch(v){case EventType::Professional:return "Professional";case EventType::Academic:return "Academic";default:return "Personal";}}
