#include "Appointment.h"
#include <utility>
Appointment::Appointment(std::string id,std::string user,std::string title,std::string desc,std::string date,std::string start,std::string end,std::string loc)
:ScheduledItems(std::move(id),std::move(user),std::move(title),std::move(desc),std::move(date)),startTime_(std::move(start)),endTime_(std::move(end)),location_(std::move(loc)){}
void Appointment::updateAppointment(const std::string& t,const std::string& d,const std::string& date,const std::string& s,const std::string& e,const std::string& l){updateCommon(t,d,date);startTime_=s;endTime_=e;location_=l;}
