#pragma once
#include <string>
#include <memory>
class ScheduledItems {
protected:
    std::string id_, userId_, title_, description_, date_;
public:
    ScheduledItems(std::string id,std::string userId,std::string title,std::string description,std::string date);
    virtual ~ScheduledItems()=default;
    const std::string& getId()const; const std::string& getUserId()const;
    const std::string& getTitle()const; const std::string& getDescription()const; const std::string& getDate()const;
    void updateCommon(const std::string& title,const std::string& description,const std::string& date);
    virtual std::string kind()const=0;
    virtual std::shared_ptr<ScheduledItems> clone()const=0;
};
