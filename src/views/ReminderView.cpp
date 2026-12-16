#include "ReminderView.h"
#include <iostream>
void ReminderView::showReminders(const std::vector<ReminderRecord>& v)const{std::cout<<"\n--- Reminders ---\n";for(auto& x:v)std::cout<<x.id<<" | "<<x.itemType<<" | "<<x.title<<" | "<<x.scheduledAt<<" | "<<x.leadTime<<'\n';if(v.empty())std::cout<<"No reminders.\n";}
void ReminderView::showNotifications(const std::vector<NotificationRecord>& v)const{std::cout<<"\n--- Notifications ---\n";for(auto& x:v)std::cout<<(x.read?"[Read] ":"[New] ")<<x.createdAt<<" | "<<x.title<<" | "<<x.message<<'\n';if(v.empty())std::cout<<"No notifications.\n";}
