#pragma once
#include <string>
struct ReminderRecord { std::string id,userId,itemId,itemType,leadTime,scheduledAt,title; bool delivered=false; };
struct NotificationRecord { std::string id,userId,reminderId,title,message,createdAt; bool read=false; };
