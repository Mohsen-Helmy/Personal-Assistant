#pragma once
#include "IScheduleRepository.h"
#include <filesystem>
class JsonScheduleRepository final:public IScheduleRepository{
 std::filesystem::path path_;
 std::vector<std::shared_ptr<ScheduledItems>> readAll()const;
 bool writeAll(const std::vector<std::shared_ptr<ScheduledItems>>&)const;
public:
 explicit JsonScheduleRepository(std::filesystem::path path);
 bool add(const ScheduledItems&)override; bool update(const ScheduledItems&)override;
 bool remove(const std::string&,const std::string&)override;
 std::shared_ptr<ScheduledItems> findById(const std::string&,const std::string&)const override;
 std::vector<std::shared_ptr<ScheduledItems>> findByUser(const std::string&)const override;
};
