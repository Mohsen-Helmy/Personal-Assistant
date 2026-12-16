#include "storage/JsonUserRepository.h"
#include "storage/JsonScheduleRepository.h"
#include "storage/JsonTaskCategoryRepository.h"
#include "storage/JsonGoalRepository.h"
#include "storage/JsonFinanceRepository.h"
#include "storage/JsonReminderRepository.h"
#include "controllers/FinanceController.h"
#include "controllers/ReminderController.h"
#include "views/FinanceView.h"
#include "views/ReminderView.h"
#include "security/PasswordHasher.h"
#include "controllers/AuthController.h"
#include "controllers/ProfileController.h"
#include "controllers/ScheduleController.h"
#include "controllers/GoalController.h"
#include "views/AuthView.h"
#include "views/ProfileView.h"
#include "views/ScheduleView.h"
#include "views/GoalView.h"
#include "storage/ReminderSyncScheduleRepository.h"
#include "util/Console.h"
#include "util/Validation.h"
#include "util/DateTime.h"
#include <functional>
#include <optional>
#include <filesystem>
#include <stdexcept>
#include <iostream>
#include <random>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <fstream>
#include <cstdlib>
#include <memory>
#include <thread>
#include <atomic>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <ctime>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

static std::filesystem::path dataDirectory(){
 wchar_t buffer[32768]{};
 const DWORD length=GetModuleFileNameW(nullptr,buffer,static_cast<DWORD>(32768));
 if(length==0||length>=32768)throw std::runtime_error("Could not determine the application directory.");
 return std::filesystem::path(std::wstring(buffer,length)).parent_path()/L"data";
}
namespace {
using Check=std::function<std::string(const std::string&)>;
std::string makeId(){
 static std::mt19937_64 gen(std::random_device{}());
 std::ostringstream s;s<<std::hex<<gen()<<gen();return s.str();
}
std::optional<std::string> ask(const std::string& prompt,const Check& check,bool hidden=false,const std::string& current=""){
 while(true){
  std::string v=hidden?console::readPassword(prompt):console::readLine(prompt);
  if(!hidden)v=validation::trim(v);
  if(validation::trim(v)=="0")return std::nullopt;
  if(validation::trim(v).empty()&&!current.empty())v=current;
  const std::string error=check(v);if(error.empty())return hidden?v:validation::trim(v);
  std::cout<<error<<" Please try again.\n";
 }
}
std::string requiredText(const std::string& v,const std::string& label){
 const auto t=validation::trim(v);if(t.empty())return label+" is required.";
 if(!validation::isEnglishAscii(t))return label+" must use English characters only.";
 return "";
}
std::string checkDate(const std::string& v){return date_time::validDate(validation::trim(v))?"":"Use a valid date in YYYY-MM-DD format.";}
std::string checkTime(const std::string& v){return date_time::validTime(validation::trim(v))?"":"Use a valid time in HH:MM format (24-hour).";}
std::string checkName(const std::string& v){return requiredText(v,"Full name");}
std::string checkEmail(const std::string& v){return validation::validEmail(validation::normalizeEmail(v))?"":"Enter a valid email address.";}
std::string checkPassword(const std::string& v){return validation::validPassword(v)?"":"Password must be at least 8 characters and contain a letter and a digit.";}
std::string checkCurrency(const std::string& v){return validation::validCurrency(validation::trim(v))?"":"Currency must be 3 letters (e.g. EGP).";}
bool confirm(const std::string& prompt){while(true){auto v=validation::normalizeEmail(console::readLine(prompt+" (Y/N): "));if(v=="y"||v=="yes")return true;if(v=="n"||v=="no")return false;std::cout<<"Enter Y or N.\n";}}
void printConflicts(const std::vector<std::string>& v){for(const auto& x:v)std::cout<<"  - "<<x<<'\n';}
void registerFlow(AuthController& auth,const IUserRepository& users){
 std::cout<<"\n--- Register (enter 0 to go back) ---\n";
 const auto name=ask("Full name: ",checkName);if(!name)return;
 const auto email=ask("Email: ",[&](const std::string& v){auto e=checkEmail(v);if(e.empty()&&users.findByEmail(validation::normalizeEmail(v)))e="This email is already registered.";return e;});if(!email)return;
 const auto pass=ask("Password: ",checkPassword,true);if(!pass)return;
 std::string msg;auth.registerUser(*name,*email,*pass,msg);std::cout<<msg<<'\n';
}
void loginFlow(AuthController& auth){
 std::cout<<"\n--- Log in (enter 0 to go back) ---\n";
 while(true){const auto email=ask("Email: ",checkEmail);if(!email)return;const auto pass=ask("Password: ",[](const std::string& v){return v.empty()?"Password is required.":"";},true);if(!pass)return;
 std::string msg;if(auth.login(*email,*pass,msg)) {std::cout<<msg<<'\n';return;}std::cout<<msg<<" Please try again.\n";}
}
void saveSession(const std::filesystem::path& file,const std::string& userId){
 std::ofstream out(file,std::ios::trunc);out<<userId;out.flush();if(!out)std::cout<<"Warning: could not save the session.\n";
}
void clearSession(const std::filesystem::path& file){std::error_code ec;std::filesystem::remove(file,ec);if(ec)std::cout<<"Warning: could not clear the saved session.\n";}
void editProfileFlow(const User& current,ProfileController& profile,const IUserRepository& users){
 std::cout<<"\n--- Edit profile ---\nPress Enter to keep the current value, or enter 0 to cancel.\n";
 const auto optional=[](const Check& c){return Check([c](const std::string& v){return validation::trim(v).empty()?std::string():c(v);});};
 auto name=ask("Full name ["+current.getFullName()+"]: ",optional(checkName));if(!name)return;
 auto email=ask("Email ["+current.getEmail()+"]: ",optional([&](const std::string& v){auto e=checkEmail(v);if(e.empty()){auto other=users.findByEmail(validation::normalizeEmail(v));if(other&&other->getId()!=current.getId())e="This email is already used by another account.";}return e;}));if(!email)return;
 auto currency=ask("Currency ["+current.getCurrency()+"]: ",optional(checkCurrency));if(!currency)return;
 std::string msg;profile.updateProfile(current.getId(),*name,*email,*currency,msg);std::cout<<msg<<'\n';
}
void changePasswordFlow(const User& current,ProfileController& profile,const PasswordHasher& hasher){
 std::cout<<"\n--- Change password (enter 0 to cancel) ---\n";
 auto oldP=ask("Current password: ",[&](const std::string& v){return hasher.verify(v,current.getPasswordHash())?"":"Current password is incorrect.";},true);if(!oldP)return;
 auto newP=ask("New password: ",checkPassword,true);if(!newP)return;
 std::string msg;profile.changePassword(current.getId(),*oldP,*newP,msg);std::cout<<msg<<'\n';
}
std::string optionalText(const std::string& prompt){
 while(true){auto v=validation::trim(console::readLine(prompt));if(validation::isEnglishAscii(v))return v;std::cout<<"Use English characters only. Please try again.\n";}
}
// Optional fields: Enter keeps the current value, 0 leaves the field empty.
std::string optionalField(const std::string& prompt,const std::string& current=""){
 const auto v=optionalText(prompt);if(v=="0")return "";return v.empty()?current:v;
}
std::optional<std::string> optionalTime(const std::string& prompt,const std::optional<std::string>& current=std::nullopt){
 while(true){auto v=validation::trim(console::readLine(prompt));if(v=="0")return std::nullopt;if(v.empty())return current;if(date_time::validTime(v))return v;std::cout<<"Use HH:MM, leave empty, or enter 0 for no time. Please try again.\n";}
}
TaskPriority readPriority(const std::string& current=""){
 while(true){std::string prompt="Priority (1 High, 2 Medium, 3 Low)";if(!current.empty())prompt+=" ["+current+"]";prompt+=": ";
 auto v=validation::trim(console::readLine(prompt));if(v.empty()&&!current.empty())v=current;if(v=="1"||v=="High")return TaskPriority::High;if(v=="2"||v=="Medium")return TaskPriority::Medium;if(v=="3"||v=="Low")return TaskPriority::Low;std::cout<<"Choose 1, 2, or 3.\n";}
}
TaskStatus readStatus(){
 while(true){auto v=validation::trim(console::readLine("Status (1 Pending, 2 In Progress, 3 Completed): "));
 if(v=="1")return TaskStatus::Pending;if(v=="2")return TaskStatus::InProgress;if(v=="3")return TaskStatus::Completed;std::cout<<"Choose 1, 2, or 3.\n";}
}
EventType readEventType(const std::string& current=""){
 while(true){auto v=validation::trim(console::readLine("Event type (1 Personal, 2 Professional, 3 Academic)"+(current.empty()?std::string():" ["+current+"]")+": "));
 if(v.empty()&&!current.empty())v=current;if(v=="1"||v=="Personal")return EventType::Personal;if(v=="2"||v=="Professional")return EventType::Professional;if(v=="3"||v=="Academic")return EventType::Academic;std::cout<<"Choose 1, 2, or 3.\n";}
}
std::string chooseCategory(ScheduleController& c,const std::string& user,const std::string& current=""){
 auto cats=c.categories(user);if(cats.empty()){std::cout<<"No task categories. Category is optional.\n";return "";}
 std::cout<<(current.empty()?"Task categories (enter an ID, or leave empty for none):\n":"Task categories (enter an ID, leave empty to keep, or - for none):\n");for(const auto& x:cats)std::cout<<x.getId()<<" | "<<x.getName()<<'\n';
 while(true){auto id=validation::trim(console::readLine(current.empty()?"Category ID: ":"Category ID ["+current+"]: "));if(id.empty())return current;if(id=="-"||id=="0")return "";
 for(const auto& x:cats)if(x.getId()==id)return id;std::cout<<"Unknown category ID. Please try again.\n";}
}
void categoryFlow(ScheduleController& c,const std::string& user,const ScheduleView& view){
 while(true){std::cout<<"\n--- Task Categories ---\n1. List categories\n2. Add category\n3. Rename category\n4. Delete category\n0. Back\nChoice: ";
 auto ch=validation::trim(console::readLine(""));if(ch=="0")return;
 if(ch=="1"){view.showCategories(c.categories(user));continue;}
 if(ch=="2"){auto n=ask("Category name: ",[](const std::string& v){return requiredText(v,"Category name");});if(!n)continue;TaskCategory x(makeId(),user,validation::trim(*n));std::string m;c.addCategory(x,m);view.message(m);}
 else if(ch=="3"){view.showCategories(c.categories(user));auto id=validation::trim(console::readLine("Category ID to rename: "));auto cats=c.categories(user);auto it=std::find_if(cats.begin(),cats.end(),[&](const auto& x){return x.getId()==id;});if(it==cats.end()){view.message("Category not found.");continue;}auto n=ask("New name: ",[](const std::string& v){return requiredText(v,"Category name");});if(!n)continue;TaskCategory x=*it;x.rename(validation::trim(*n));std::string m;c.renameCategory(x,m);view.message(m);}
 else if(ch=="4"){view.showCategories(c.categories(user));auto id=validation::trim(console::readLine("Category ID to delete: "));if(!confirm("Delete this category?"))continue;std::string m;c.deleteCategory(id,user,m);view.message(m);}
 else view.message("Invalid choice.");
 }
}
void scheduleFlow(ScheduleController& c,GoalController& goals,const std::string& user){
 ScheduleView view;
 while(true){
  std::cout<<"\n=== Schedule Management ===\n1. View all schedule items\n2. Filter tasks\n3. Add task\n4. Edit task\n5. Change task status\n6. Delete task\n7. Add appointment\n8. Edit appointment\n9. Delete appointment\n10. Add event\n11. Edit event\n12. Delete event\n13. Manage task categories\n14. View appointments by day\n15. View appointments by week\n0. Back\nChoice: ";
  auto ch=validation::trim(console::readLine(""));
  if(ch=="0")return;
  if(ch=="1"){view.showItems(c.list(user));}
  else if(ch=="2"){
   std::string s,p,cat;
   while(true){s=validation::trim(console::readLine("Status filter (Pending / In Progress / Completed / Overdue, empty for all): "));if(s.empty()||s=="Pending"||s=="In Progress"||s=="Completed"||s=="Overdue")break;std::cout<<"Invalid status filter. Please try again.\n";}
   while(true){p=validation::trim(console::readLine("Priority filter (High / Medium / Low, empty for all): "));if(p.empty()||p=="High"||p=="Medium"||p=="Low")break;std::cout<<"Invalid priority filter. Please try again.\n";}
   while(true){cat=validation::trim(console::readLine("Category ID filter (empty for all): "));if(cat.empty())break;auto categories=c.categories(user);if(std::any_of(categories.begin(),categories.end(),[&](const auto& x){return x.getId()==cat;}))break;std::cout<<"Unknown category ID. Please try again.\n";}
   view.showItems(c.findTasks(user,s,p,cat));
  }
  else if(ch=="3"){
   auto title=ask("Title: ",[](const std::string& v){return requiredText(v,"Title");});if(!title)continue;
   auto date=ask("Due date (YYYY-MM-DD): ",checkDate);if(!date)continue;
   auto desc=optionalField("Description (optional): ");auto time=optionalTime("Due time (HH:MM, optional): ");
   auto pri=readPriority();auto cat=chooseCategory(c,user);
   Task t(makeId(),user,validation::trim(*title),desc,*date,time,pri,TaskStatus::Pending,cat);
   if(time){auto conflicts=c.taskConflicts(user,*date,*time);if(!conflicts.empty()){std::cout<<"Warning: this due time falls inside an appointment:\n";printConflicts(conflicts);}}
   std::string m;c.addTask(t,m);view.message(m);
  }
  else if(ch=="4"){
   view.showItems(c.findTasks(user));auto id=validation::trim(console::readLine("Task ID to edit: "));
   auto all=c.list(user);std::shared_ptr<Task> old;for(auto& p:all)if(p->getId()==id)old=std::dynamic_pointer_cast<Task>(p);
   if(!old){view.message("Task not found.");continue;}
   auto title=ask("Title ["+old->getTitle()+"]: ",[](const std::string& v){return requiredText(v,"Title");},false,old->getTitle());if(!title)continue;
   auto date=ask("Due date ["+old->getDate()+"]: ",checkDate,false,old->getDate());if(!date)continue;
   auto desc=optionalField("Description ["+old->getDescription()+"] (0 to clear): ",old->getDescription());auto time=optionalTime("Due time ["+old->getDueTime().value_or("none")+"] (HH:MM; 0 to clear): ",old->getDueTime());
   auto pri=readPriority(toString(old->getPriority()));auto cat=chooseCategory(c,user,old->getCategoryId());
   Task t(old->getId(),user,validation::trim(*title),desc,*date,time,pri,old->getStatus(),cat);
   if(time){auto conflicts=c.taskConflicts(user,*date,*time);if(!conflicts.empty()){std::cout<<"Warning: possible scheduling conflict:\n";printConflicts(conflicts);}}
   std::string m;c.updateTask(t,m);view.message(m);
  }
  else if(ch=="5"){
   view.showItems(c.findTasks(user));auto id=validation::trim(console::readLine("Task ID: "));auto st=readStatus();std::string m;c.updateTaskStatus(id,user,st,m);view.message(m);
   // Recalculate goal progress after a linked task changes status.
   goals.list(user);
  }
  else if(ch=="6"){
   view.showItems(c.findTasks(user));auto id=validation::trim(console::readLine("Task ID to delete: "));
   if(!confirm("Delete this task?"))continue;std::string m;goals.removeTaskAndUnlink(id,user,m);view.message(m);
  }
  else if(ch=="7"){
   auto title=ask("Title: ",[](const std::string& v){return requiredText(v,"Title");});if(!title)continue;
   auto date=ask("Date (YYYY-MM-DD): ",checkDate);if(!date)continue;auto start=ask("Start time (HH:MM): ",checkTime);if(!start)continue;
   auto end=ask("End time (HH:MM): ",[&](const std::string& v){auto e=checkTime(v);if(e.empty()&&validation::trim(v)<=*start)e="End time must be after start time.";return e;});if(!end)continue;
   auto loc=optionalField("Location (optional): ");auto notes=optionalField("Notes (optional): ");
   auto conflicts=c.appointmentConflicts(user,*date,*start,*end);if(!conflicts.empty()){std::cout<<"Appointment conflicts detected:\n";printConflicts(conflicts);if(!confirm("Save anyway?"))continue;}
   Appointment a(makeId(),user,*title,notes,*date,*start,*end,loc);std::string m;c.addAppointment(a,m);view.message(m);
  }
  else if(ch=="8"){
   auto all=c.list(user);std::vector<std::shared_ptr<ScheduledItems>> ap;for(auto& p:all)if(std::dynamic_pointer_cast<Appointment>(p))ap.push_back(p);view.showItems(ap);
   auto id=validation::trim(console::readLine("Appointment ID to edit: "));std::shared_ptr<Appointment> old;for(auto& p:ap)if(p->getId()==id)old=std::dynamic_pointer_cast<Appointment>(p);
   if(!old){view.message("Appointment not found.");continue;}
   auto title=ask("Title ["+old->getTitle()+"]: ",[](const std::string& v){return requiredText(v,"Title");},false,old->getTitle());if(!title)continue;
   auto date=ask("Date ["+old->getDate()+"]: ",checkDate,false,old->getDate());if(!date)continue;auto start=ask("Start time ["+old->getStartTime()+"]: ",checkTime,false,old->getStartTime());if(!start)continue;
   auto end=ask("End time ["+old->getEndTime()+"]: ",[&](const std::string& v){auto e=checkTime(v);if(e.empty()&&validation::trim(v)<=*start)e="End time must be after start time.";return e;},false,old->getEndTime());if(!end)continue;
   auto loc=optionalField("Location ["+old->getLocation()+"] (0 to clear): ",old->getLocation());auto notes=optionalField("Notes ["+old->getDescription()+"] (0 to clear): ",old->getDescription());
   auto conflicts=c.appointmentConflicts(user,*date,*start,*end,id);if(!conflicts.empty()){std::cout<<"Appointment conflicts detected:\n";printConflicts(conflicts);if(!confirm("Save anyway?"))continue;}
   old->updateAppointment(*title,notes,*date,*start,*end,loc);std::string m;c.updateAppointment(*old,m);view.message(m);
  }
  else if(ch=="9"||ch=="12"){
   auto all=c.list(user);std::vector<std::shared_ptr<ScheduledItems>> selected;for(auto& p:all)if((ch=="9"&&p->kind()=="Appointment")||(ch=="12"&&p->kind()=="Event"))selected.push_back(p);view.showItems(selected);
   auto id=validation::trim(console::readLine("Item ID to delete: "));if(std::none_of(selected.begin(),selected.end(),[&](const auto& p){return p->getId()==id;})){view.message("Item not found.");continue;}if(!confirm("Delete this item?"))continue;std::string m;c.deleteItem(id,user,m);view.message(m);
  }
  else if(ch=="10"){
   auto title=ask("Title: ",[](const std::string& v){return requiredText(v,"Title");});if(!title)continue;
   auto date=ask("Date (YYYY-MM-DD): ",checkDate);if(!date)continue;auto time=ask("Time (HH:MM): ",checkTime);if(!time)continue;
   auto type=readEventType();auto loc=optionalField("Location (optional): ");auto notes=optionalField("Notes (optional): ");
   Event e(makeId(),user,*title,notes,*date,type,*time,loc);std::string m;c.addEvent(e,m);view.message(m);
  }
  else if(ch=="11"){
   auto all=c.list(user);std::vector<std::shared_ptr<ScheduledItems>> ev;for(auto& p:all)if(p->kind()=="Event")ev.push_back(p);view.showItems(ev);
   auto id=validation::trim(console::readLine("Event ID to edit: "));std::shared_ptr<Event> old;for(auto& p:ev)if(p->getId()==id)old=std::dynamic_pointer_cast<Event>(p);
   if(!old){view.message("Event not found.");continue;}
   auto title=ask("Title ["+old->getTitle()+"]: ",[](const std::string& v){return requiredText(v,"Title");},false,old->getTitle());if(!title)continue;
   auto date=ask("Date ["+old->getDate()+"]: ",checkDate,false,old->getDate());if(!date)continue;auto time=ask("Time ["+old->getTime()+"]: ",checkTime,false,old->getTime());if(!time)continue;
   auto type=readEventType(toString(old->getEventType()));auto loc=optionalField("Location ["+old->getLocation()+"] (0 to clear): ",old->getLocation());auto notes=optionalField("Notes ["+old->getDescription()+"] (0 to clear): ",old->getDescription());
   old->updateEvent(*title,notes,*date,type,*time,loc);std::string m;c.updateEvent(*old,m);view.message(m);
  }
  else if(ch=="13")categoryFlow(c,user,view);
  else if(ch=="14"||ch=="15"){
   auto date=ask(ch=="14"?"Date (YYYY-MM-DD): ":"Week starting date (YYYY-MM-DD): ",checkDate);if(!date)continue;
   const auto end=ch=="14"?*date:date_time::addDays(*date,7);auto all=c.list(user);std::vector<std::shared_ptr<ScheduledItems>> selected;
   for(auto& p:all)if(p->kind()=="Appointment"&&p->getDate()>=*date&&(ch=="14"?p->getDate()==*date:p->getDate()<end))selected.push_back(p);
   view.showItems(selected);
  }
  else view.message("Invalid choice.");
 }
}
void goalFlow(GoalController& c,ScheduleController& schedule,const std::string& user){
 GoalView view;
 while(true){
  std::cout<<"\n=== Goal Management ===\n1. View goals and progress\n2. Create goal\n3. Edit goal\n4. Link task\n5. Unlink task\n6. Archive goal\n7. Delete goal\n0. Back\nChoice: ";
  auto ch=validation::trim(console::readLine(""));if(ch=="0")return;
  auto goals=c.list(user);
  if(ch=="1"){std::vector<double> p;for(const auto& g:goals)p.push_back(c.progress(g));view.show(goals,p);}
  else if(ch=="2"){
   auto title=ask("Goal title: ",[](const std::string& v){return requiredText(v,"Goal title");});if(!title)continue;
   auto date=ask("Target date (YYYY-MM-DD): ",checkDate);if(!date)continue;auto desc=optionalField("Description (optional): ");
   Goal g(makeId(),user,*title,desc,*date);std::string m;c.add(g,m);view.message(m);
  }
  else if(ch=="3"){
   view.show(goals,[&](){std::vector<double> p;for(const auto& g:goals)p.push_back(c.progress(g));return p;}());
   auto id=validation::trim(console::readLine("Goal ID to edit: "));auto it=std::find_if(goals.begin(),goals.end(),[&](const Goal& g){return g.getId()==id;});if(it==goals.end()){view.message("Goal not found.");continue;}
   auto title=ask("Title ["+it->getTitle()+"]: ",[](const std::string& v){return requiredText(v,"Title");},false,it->getTitle());if(!title)continue;
   auto date=ask("Target date ["+it->getTargetDate()+"]: ",checkDate,false,it->getTargetDate());if(!date)continue;auto desc=optionalField("Description ["+it->getDescription()+"] (0 to clear): ",it->getDescription());
   Goal g=*it;g.update(*title,desc,*date);std::string m;c.update(g,m);view.message(m);
  }
  else if(ch=="4"||ch=="5"){
   view.show(goals,[&](){std::vector<double> p;for(const auto& g:goals)p.push_back(c.progress(g));return p;}());
   auto gid=validation::trim(console::readLine("Goal ID: "));
   auto tasks=schedule.findTasks(user);view.message("Available tasks:");
   for(const auto& p:tasks)std::cout<<p->getId()<<" | "<<p->getTitle()<<" | "<<toString(std::dynamic_pointer_cast<Task>(p)->getStatus())<<'\n';
   auto tid=validation::trim(console::readLine("Task ID: "));std::string m;if(ch=="4")c.linkTask(gid,tid,user,m);else c.unlinkTask(gid,tid,user,m);view.message(m);
  }
  else if(ch=="6"||ch=="7"){
   view.show(goals,[&](){std::vector<double> p;for(const auto& g:goals)p.push_back(c.progress(g));return p;}());
   auto id=validation::trim(console::readLine("Goal ID: "));
   if(!confirm(ch=="6"?"Archive this goal?":"Delete this goal and all tasks linked to it?"))continue;
   std::string m;if(ch=="6")c.archive(id,user,m);else c.deleteGoal(id,user,m);view.message(m);
  }
  else view.message("Invalid choice.");
 }
}

void seedExpenseCategories(FinanceController& f,const std::string& user){
 const std::vector<std::string> names={"Food","Transport","Education","Bills","Entertainment","Health","Shopping","Other"};
 auto existing=f.categories(user);for(const auto& n:names)if(std::none_of(existing.begin(),existing.end(),[&](const auto& c){return c.name==n;})){ExpenseCategoryRecord c{makeId(),user,n,true};std::string m;f.addCategory(c,m);}
}
std::string monthEndDate(const std::string& date){int y=std::stoi(date.substr(0,4)),m=std::stoi(date.substr(5,2));int days=(m==4||m==6||m==9||m==11)?30:31;if(m==2){bool leap=(y%4==0&&y%100!=0)||y%400==0;days=leap?29:28;}std::ostringstream out;out<<date.substr(0,7)<<'-'<<std::setw(2)<<std::setfill('0')<<days;return out.str();}
bool validAmount(const std::string& s){if(s.empty())return false;int dots=0,dec=0;bool after=false;for(char c:s){if(c=='.'){if(++dots>1)return false;after=true;}else if(c>='0'&&c<='9'){if(after)++dec;}else return false;}return std::atof(s.c_str())>0&&dec<=2;}
void financeFlow(FinanceController& f,const std::string& user){
 FinanceView view;seedExpenseCategories(f,user);
 while(true){std::cout<<"\n=== Financial Management ===\n1. Expense categories\n2. Budgets\n3. Expenses\n4. Financial summary\n0. Back\nChoice: ";auto ch=validation::trim(console::readLine(""));if(ch=="0")return;
 if(ch=="1"){while(true){std::cout<<"\n--- Expense Categories ---\n1. List\n2. Add custom category\n3. Rename custom category\n4. Delete custom category\n0. Back\nChoice: ";auto c=validation::trim(console::readLine(""));if(c=="0")break;auto cats=f.categories(user);if(c=="1")view.showCategories(cats);else if(c=="2"){auto n=ask("Category name: ",[](const std::string& x){return requiredText(x,"Category name");});if(n){ExpenseCategoryRecord x{makeId(),user,*n,false};std::string m;f.addCategory(x,m);std::cout<<m<<'\n';}}else if(c=="3"||c=="4"){view.showCategories(cats);auto id=validation::trim(console::readLine("Category ID: "));auto it=std::find_if(cats.begin(),cats.end(),[&](auto& x){return x.id==id;});if(it==cats.end()||it->predefined){std::cout<<"Custom category not found.\n";continue;}std::string m;if(c=="3"){auto n=ask("New name: ",[](const std::string& x){return requiredText(x,"Category name");});if(n){auto x=*it;x.name=*n;f.renameCategory(x,m);std::cout<<m<<'\n';}}else if(confirm("Delete this category?")){f.deleteCategory(id,user,m);std::cout<<m<<'\n';}}else std::cout<<"Invalid choice.\n";}}
 else if(ch=="2"){while(true){std::cout<<"\n--- Budgets ---\n1. List budgets\n2. Add budget\n3. Edit budget\n4. Delete budget\n0. Back\nChoice: ";auto c=validation::trim(console::readLine(""));if(c=="0")break;auto bs=f.budgets(user);if(c=="1"){view.showBudgets(bs);for(auto& b:bs)std::cout<<"  "<<b.name<<": "<<f.budgetStatus(user,b)<<'\n';}else if(c=="2"||c=="3"){std::string id;if(c=="3"){view.showBudgets(bs);id=validation::trim(console::readLine("Budget ID: "));}auto old=std::find_if(bs.begin(),bs.end(),[&](auto& x){return x.id==id;});if(c=="3"&&old==bs.end()){std::cout<<"Budget not found.\n";continue;}BudgetRecord b;if(c=="3")b=*old;else{b.id=makeId();b.userId=user;}auto n=ask("Budget name: ",[](const std::string& x){return requiredText(x,"Name");},false,b.name);if(!n)continue;b.name=*n;auto amount=ask("Amount: ",[](const std::string& x){return validAmount(x)?std::string():"Enter a positive amount with at most 2 decimals.";},false,b.amount);if(!amount)continue;b.amount=*amount;std::cout<<"Period: 1 Weekly, 2 Monthly, 3 Custom range\n";auto per=validation::trim(console::readLine(b.period.empty()?"Choice: ":"Choice [keep "+b.period+"]: "));if(per.empty())per=b.period=="Weekly"?"1":b.period=="Monthly"?"2":b.period=="Custom"?"3":"";if(per=="1")b.period="Weekly";else if(per=="2")b.period="Monthly";else if(per=="3")b.period="Custom";else{std::cout<<"Invalid period.\n";continue;}auto sd=ask("Start date (YYYY-MM-DD): ",checkDate,false,b.startDate);if(!sd)continue;b.startDate=*sd;if(b.period=="Weekly"){b.endDate=date_time::addDays(*sd,6);}else if(b.period=="Monthly"){if(sd->substr(8,2)!="01"){std::cout<<"A monthly budget must start on the first day of a month.\n";continue;}b.endDate=monthEndDate(*sd);}else{auto ed=ask("End date (YYYY-MM-DD): ",[&](const std::string& x){auto e=checkDate(x);if(e.empty()&&x<*sd)e="End date must not precede start date.";return e;},false,b.endDate);if(!ed)continue;b.endDate=*ed;}auto cats=f.categories(user);view.showCategories(cats);{auto cid=validation::trim(console::readLine(c=="3"?"Category ID (Enter to keep, 0 for overall budget): ":"Category ID (empty for overall budget): "));if(cid=="0"||cid=="-")b.categoryId.clear();else if(!cid.empty())b.categoryId=cid;}if(!b.categoryId.empty()&&std::none_of(cats.begin(),cats.end(),[&](auto& x){return x.id==b.categoryId;})){std::cout<<"Unknown category.\n";continue;}auto th=ask("Alert threshold % (1-100, default 80): ",[](const std::string& x){if(x.empty())return std::string();try{int v=std::stoi(x);return v>=1&&v<=100?std::string():"Enter 1 to 100.";}catch(...){return std::string("Enter 1 to 100.");}},false,b.threshold.empty()?"80":b.threshold);if(!th)continue;b.threshold=th->empty()?"80":*th;b.thresholdAlerted=false;b.overspendAlerted=false;std::string m;f.saveBudget(b,m);std::cout<<m<<'\n';}else if(c=="4"){view.showBudgets(bs);auto id=validation::trim(console::readLine("Budget ID: "));if(confirm("Delete this budget?")){std::string m;f.deleteBudget(id,user,m);std::cout<<m<<'\n';}}else std::cout<<"Invalid choice.\n";}}
 else if(ch=="3"){while(true){std::cout<<"\n--- Expenses ---\n1. List expenses\n2. Add expense\n3. Edit expense\n4. Delete expense\n0. Back\nChoice: ";auto c=validation::trim(console::readLine(""));if(c=="0")break;auto es=f.expenses(user);if(c=="1")view.showExpenses(es);else if(c=="2"||c=="3"){std::string id;auto old=es.end();if(c=="3"){view.showExpenses(es);id=validation::trim(console::readLine("Expense ID: "));old=std::find_if(es.begin(),es.end(),[&](auto& x){return x.id==id;});if(old==es.end()){std::cout<<"Expense not found.\n";continue;}}ExpenseRecord e;if(c=="3")e=*old;else{e.id=makeId();e.userId=user;}auto amount=ask("Amount: ",[](const std::string& x){return validAmount(x)?std::string():"Enter a positive amount with at most 2 decimals.";},false,e.amount);if(!amount)continue;e.amount=*amount;auto date=ask("Date (YYYY-MM-DD): ",[&](const std::string& x){auto z=checkDate(x);if(z.empty()&&x>date_time::today())z="Expense date cannot be in the future.";return z;},false,e.date);if(!date)continue;e.date=*date;auto cats=f.categories(user);view.showCategories(cats);auto cat=ask("Category ID: ",[&](const std::string& x){return std::any_of(cats.begin(),cats.end(),[&](auto& q){return q.id==x;})?std::string():"Select a valid category.";},false,e.categoryId);if(!cat)continue;e.categoryId=*cat;e.description=optionalField("Description (optional, max 200): ",e.description);if(e.description.size()>200){std::cout<<"Description too long.\n";continue;}std::string m;f.saveExpense(e,m);std::cout<<m<<'\n';for(const auto& a:f.collectAlerts(user))std::cout<<"[ALERT] "<<a<<'\n';}else if(c=="4"){view.showExpenses(es);auto id=validation::trim(console::readLine("Expense ID: "));if(confirm("Delete this expense?")){std::string m;f.deleteExpense(id,user,m);std::cout<<m<<'\n';for(const auto& a:f.collectAlerts(user))std::cout<<"[ALERT] "<<a<<'\n';}}else std::cout<<"Invalid choice.\n";}}
 else if(ch=="4"){auto from=ask("From date (YYYY-MM-DD): ",checkDate);if(!from)continue;auto to=ask("To date (YYYY-MM-DD): ",[&](const std::string& x){auto e=checkDate(x);if(e.empty()&&x<*from)e="End date must not precede start date.";return e;});if(!to)continue;auto es=f.expenses(user);double total=0;for(auto& e:es)if(e.date>=*from&&e.date<=*to)total+=std::atof(e.amount.c_str());std::cout<<"Total expenses from "<<*from<<" to "<<*to<<": "<<total<<'\n';auto cats=f.categories(user);for(auto& c:cats){double v=0;for(auto& e:es)if(e.categoryId==c.id&&e.date>=*from&&e.date<=*to)v+=std::atof(e.amount.c_str());if(v>0)std::cout<<c.name<<": "<<v<<'\n';}auto bs=f.budgets(user);for(auto& b:bs)std::cout<<"Budget "<<b.name<<" | "<<f.budgetStatus(user,b)<<'\n';for(const auto& a:f.collectAlerts(user))std::cout<<"[ALERT] "<<a<<'\n';}
 else std::cout<<"Invalid choice.\n";
 }
}
void reminderFlow(ReminderController& r,ScheduleController& schedule,const std::string& user){ReminderView view;while(true){r.processDue(user);std::cout<<"\n=== Reminders & Notifications ===\n1. View reminders\n2. Add reminder\n3. Delete reminder\n4. View notifications\n0. Back\nChoice: ";auto ch=validation::trim(console::readLine(""));if(ch=="0")return;if(ch=="1")view.showReminders(r.list(user));else if(ch=="2"){auto items=schedule.list(user);std::vector<std::shared_ptr<ScheduledItems>> eligible;for(auto& p:items)if(p->kind()=="Appointment"||p->kind()=="Event"||p->kind()=="Task")eligible.push_back(p);for(auto& p:eligible){std::string at=p->getDate();if(auto a=std::dynamic_pointer_cast<Appointment>(p))at+=" "+a->getStartTime();else if(auto e=std::dynamic_pointer_cast<Event>(p))at+=" "+e->getTime();else if(auto t=std::dynamic_pointer_cast<Task>(p)){if(!t->getDueTime())continue;at+=" "+*t->getDueTime();}std::cout<<p->getId()<<" | "<<p->kind()<<" | "<<p->getTitle()<<" | "<<at<<'\n';}auto id=validation::trim(console::readLine("Item ID: "));auto it=std::find_if(eligible.begin(),eligible.end(),[&](auto& p){return p->getId()==id;});if(it==eligible.end()){std::cout<<"Scheduled item not found or has no due time.\n";continue;}std::string at=(*it)->getDate();if(auto a=std::dynamic_pointer_cast<Appointment>(*it))at+=" "+a->getStartTime();else if(auto e=std::dynamic_pointer_cast<Event>(*it))at+=" "+e->getTime();else if(auto t=std::dynamic_pointer_cast<Task>(*it))at+=" "+t->getDueTime().value_or("");std::cout<<"Lead time: 1 At time, 2 1 hour, 3 1 day, 4 1 week\n";auto l=validation::trim(console::readLine("Choice: "));std::string lead=l=="1"?"At time":l=="2"?"1 hour":l=="3"?"1 day":l=="4"?"1 week":"";if(lead.empty()){std::cout<<"Invalid lead time.\n";continue;}ReminderRecord x{makeId(),user,id,(*it)->kind(),lead,at,(*it)->getTitle(),false};std::string m;r.add(x,m);std::cout<<m<<'\n';}else if(ch=="3"){view.showReminders(r.list(user));auto id=validation::trim(console::readLine("Reminder ID: "));if(confirm("Delete this reminder?")){std::string m;r.remove(id,user,m);std::cout<<m<<'\n';}}else if(ch=="4")view.showNotifications(r.notifications(user));else std::cout<<"Invalid choice.\n";}}
class ReminderWorker {
 ReminderController& controller_; std::atomic<bool> running_{true}; std::mutex userMutex_; std::condition_variable wake_; std::string userId_; std::thread thread_;
public: explicit ReminderWorker(ReminderController& c):controller_(c),thread_([this](){while(running_){std::string id;{std::lock_guard<std::mutex> lock(userMutex_);id=userId_;}if(!id.empty()){try{controller_.processDue(id);}catch(...){}}std::unique_lock<std::mutex> wait(userMutex_);wake_.wait_for(wait,std::chrono::seconds(10),[this]{return !running_.load();});}}){}
 void setUser(const std::string& id){std::lock_guard<std::mutex> lock(userMutex_);userId_=id;}
 ~ReminderWorker(){{std::lock_guard<std::mutex> lock(userMutex_);running_=false;}wake_.notify_all();if(thread_.joinable())thread_.join();}
};
void dashboardFlow(FinanceController& finance,ReminderController& reminders,ScheduleController& schedule,GoalController& goals,const std::string& user){
 const auto today=date_time::today(),end=date_time::addDays(today,7);std::cout<<"\n=== Dashboard ===\n";for(const auto& alert:finance.collectAlerts(user))std::cout<<"[ALERT] "<<alert<<"\n";std::cout<<"Upcoming schedule (next 7 days):\n";for(auto& p:schedule.list(user))if(p->getDate()>=today&&p->getDate()<=end&&(p->kind()=="Appointment"||p->kind()=="Event"))std::cout<<p->getDate()<<" | "<<p->kind()<<" | "<<p->getTitle()<<'\n';
 std::cout<<"Tasks:\n";for(auto& p:schedule.findTasks(user))if(auto t=std::dynamic_pointer_cast<Task>(p))if(t->getStatus()!=TaskStatus::Completed)std::cout<<t->getDate()<<" | "<<toString(t->getStatus())<<" | "<<t->getTitle()<<'\n';
 std::cout<<"Active goals:\n";for(auto& g:goals.list(user))if(g.getStatus()==GoalStatus::Active)std::cout<<g.getTitle()<<" | "<<goals.progress(g)<<"%\n";
 std::cout<<"Budget status:\n";for(auto& b:finance.budgets(user))std::cout<<b.name<<" | "<<finance.budgetStatus(user,b)<<'\n';ReminderView rv;rv.showNotifications(reminders.notifications(user));
}
}
int main(){
 try{
  console::init();const auto data=dataDirectory();
  JsonUserRepository users(data/L"users.json");JsonScheduleRepository scheduleRepo(data/L"schedule.json");
  JsonTaskCategoryRepository categoryRepo(data/L"task_categories.json");JsonGoalRepository goalRepo(data/L"goals.json");JsonFinanceRepository financeRepo(data/L"finance.json");JsonReminderRepository reminderRepo(data/L"reminders.json");
  PasswordHasher hasher;AuthController auth(users,hasher);ProfileController profile(users,hasher);
  ReminderController reminders(reminderRepo);ReminderSyncScheduleRepository syncedSchedule(scheduleRepo,reminders);
  ScheduleController schedule(syncedSchedule,categoryRepo);GoalController goals(goalRepo,syncedSchedule);FinanceController finance(financeRepo);
  AuthView authView;ProfileView profileView;ReminderWorker reminderWorker(reminders);bool running=true;
  const auto session=data/L"session.txt";{std::ifstream in(session);std::string id;if(in>>id)auth.restoreSession(id);}
  while(running){
   try{
    if(!auth.isLoggedIn()){
     reminderWorker.setUser("");authView.showLoggedOutMenu();auto ch=validation::trim(console::readLine(""));
     if(ch=="1")registerFlow(auth,users);else if(ch=="2"){loginFlow(auth);if(auth.isLoggedIn())saveSession(session,auth.currentUser()->getId());}else if(ch=="0")running=false;else authView.showMessage("Invalid choice.");
    }else{
     auth.refreshCurrentUser();const User current=*auth.currentUser();reminderWorker.setUser(current.getId());authView.showLoggedInMenu(current.getFullName());
     auto ch=validation::trim(console::readLine(""));
     if(ch=="1")profileView.display(current);
     else if(ch=="2"){editProfileFlow(current,profile,users);auth.refreshCurrentUser();}
     else if(ch=="3"){changePasswordFlow(current,profile,hasher);auth.refreshCurrentUser();}
     else if(ch=="4")scheduleFlow(schedule,goals,current.getId());
     else if(ch=="5")goalFlow(goals,schedule,current.getId());
     else if(ch=="6")financeFlow(finance,current.getId());
     else if(ch=="7")reminderFlow(reminders,schedule,current.getId());
     else if(ch=="8")dashboardFlow(finance,reminders,schedule,goals,current.getId());
     else if(ch=="9"){auth.logout();clearSession(session);authView.showMessage("Logged out successfully.");}
     else if(ch=="0")running=false;else authView.showMessage("Invalid choice.");
    }
   }catch(const InputClosed&){throw;}catch(const std::exception& e){std::cerr<<"Error: "<<e.what()<<'\n';}
  }
  auth.logout();
 }catch(const InputClosed&){std::cout<<"\nInput closed. Goodbye.\n";}
 catch(const std::exception& e){std::cerr<<"Fatal error: "<<e.what()<<'\n';return 1;}
 return 0;
}
