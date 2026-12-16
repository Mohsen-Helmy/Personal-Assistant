#pragma once
#include "../models/ScheduledItems.h"
#include <memory>
#include <string>
#include <vector>
class IScheduleRepository {
public:
    virtual ~IScheduleRepository()=default;
    virtual bool add(const ScheduledItems& item)=0;
    virtual bool update(const ScheduledItems& item)=0;
    virtual bool remove(const std::string& id,const std::string& userId)=0;
    virtual std::shared_ptr<ScheduledItems> findById(const std::string& id,const std::string& userId)const=0;
    virtual std::vector<std::shared_ptr<ScheduledItems>> findByUser(const std::string& userId)const=0;
};
