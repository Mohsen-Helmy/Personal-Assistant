#include "ScheduleView.h"
#include "../models/Task.h"
#include "../models/Appointment.h"
#include "../models/Event.h"
#include <iostream>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
namespace {
WORD statusColor(TaskStatus status){
 switch(status){case TaskStatus::InProgress:return 11;case TaskStatus::Completed:return 10;case TaskStatus::Overdue:return 12;default:return 7;}
}
void printStatus(TaskStatus status){
 HANDLE out=GetStdHandle(STD_OUTPUT_HANDLE);CONSOLE_SCREEN_BUFFER_INFO info{};
 const bool hasInfo=GetConsoleScreenBufferInfo(out,&info)!=0;
 if(hasInfo)SetConsoleTextAttribute(out,statusColor(status));
 std::cout<<toString(status);
 if(hasInfo)SetConsoleTextAttribute(out,info.wAttributes);
}
}
void ScheduleView::showItems(const std::vector<std::shared_ptr<ScheduledItems>>& items)const{
 if(items.empty()){std::cout<<"No schedule items found.\n";return;}
 for(const auto& p:items){
  std::cout<<"ID: "<<p->getId()<<" | "<<p->getDate()<<" | "<<p->kind()<<" | "<<p->getTitle();
  if(auto t=std::dynamic_pointer_cast<Task>(p)){std::cout<<" | ";printStatus(t->getStatus());std::cout<<" | "<<toString(t->getPriority())<<" | Due: "<<t->getDueTime().value_or("Any time");}
  else if(auto a=std::dynamic_pointer_cast<Appointment>(p))std::cout<<" | "<<a->getStartTime()<<"-"<<a->getEndTime();
  else if(auto e=std::dynamic_pointer_cast<Event>(p))std::cout<<" | "<<toString(e->getEventType())<<" | "<<e->getTime();
  std::cout<<"\n";
 }
}
void ScheduleView::showCategories(const std::vector<TaskCategory>& v)const{if(v.empty()){std::cout<<"No task categories.\n";return;}for(const auto& c:v)std::cout<<c.getId()<<" | "<<c.getName()<<"\n";}
void ScheduleView::message(const std::string& m)const{std::cout<<m<<'\n';}
