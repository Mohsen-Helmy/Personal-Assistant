#pragma once
#include "ScheduledItems.h"
class Appointment final : public ScheduledItems {
    std::string startTime_,endTime_,location_;
public:
    Appointment(std::string id,std::string userId,std::string title,std::string description,std::string date,
                std::string startTime,std::string endTime,std::string location);
    std::string kind()const override{return "Appointment";}
    std::shared_ptr<ScheduledItems> clone()const override{return std::make_shared<Appointment>(*this);}
    const std::string& getStartTime()const{return startTime_;} const std::string& getEndTime()const{return endTime_;}
    const std::string& getLocation()const{return location_;}
    void updateAppointment(const std::string& title,const std::string& desc,const std::string& date,
                           const std::string& start,const std::string& end,const std::string& location);
};
