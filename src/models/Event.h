#pragma once
#include "ScheduledItems.h"
enum class EventType { Personal, Professional, Academic };
class Event final : public ScheduledItems {
    EventType eventType_; std::string time_,location_;
public:
    Event(std::string id,std::string userId,std::string title,std::string description,std::string date,
          EventType type,std::string time,std::string location);
    std::string kind()const override{return "Event";}
    std::shared_ptr<ScheduledItems> clone()const override{return std::make_shared<Event>(*this);}
    EventType getEventType()const{return eventType_;} const std::string& getTime()const{return time_;}
    const std::string& getLocation()const{return location_;}
    void updateEvent(const std::string& title,const std::string& desc,const std::string& date,EventType type,const std::string& time,const std::string& location);
};
std::string toString(EventType value);
