#ifndef NOMINMAX
#define NOMINMAX
#endif
#include "JsonFinanceRepository.h"
#include "JsonValue.h"
#include <fstream>
#include <iterator>
#include <algorithm>
#include <stdexcept>
#include <windows.h>
namespace {
std::string val(const JsonValue& j,const char* k){return j.contains(k)?j.at(k).asString():std::string();}
JsonValue obj(const ExpenseCategoryRecord& x){JsonValue j=JsonValue::object();j["id"]=x.id;j["userId"]=x.userId;j["name"]=x.name;j["predefined"]=x.predefined?"1":"0";return j;}
JsonValue obj(const BudgetRecord& x){JsonValue j=JsonValue::object();j["id"]=x.id;j["userId"]=x.userId;j["name"]=x.name;j["amount"]=x.amount;j["period"]=x.period;j["startDate"]=x.startDate;j["endDate"]=x.endDate;j["categoryId"]=x.categoryId;j["threshold"]=x.threshold;j["thresholdAlerted"]=x.thresholdAlerted?"1":"0";j["overspendAlerted"]=x.overspendAlerted?"1":"0";return j;}
JsonValue obj(const ExpenseRecord& x){JsonValue j=JsonValue::object();j["id"]=x.id;j["userId"]=x.userId;j["amount"]=x.amount;j["date"]=x.date;j["categoryId"]=x.categoryId;j["description"]=x.description;return j;}
}
JsonFinanceRepository::JsonFinanceRepository(std::filesystem::path p):path_(std::move(p)){if(!path_.parent_path().empty())std::filesystem::create_directories(path_.parent_path());if(!std::filesystem::exists(path_)){std::ofstream o(path_);o<<"{\"categories\":[],\"budgets\":[],\"expenses\":[]}\n";}load();}
void JsonFinanceRepository::load(){std::ifstream in(path_);if(!in)throw std::runtime_error("Could not open finance.json");std::string s((std::istreambuf_iterator<char>(in)),{});auto j=JsonValue::parse(s);cats_.clear();budgets_.clear();expenses_.clear();for(auto& x:j.at("categories").items())cats_.push_back({val(x,"id"),val(x,"userId"),val(x,"name"),val(x,"predefined")=="1"});for(auto& x:j.at("budgets").items())budgets_.push_back({val(x,"id"),val(x,"userId"),val(x,"name"),val(x,"amount"),val(x,"period"),val(x,"startDate"),val(x,"endDate"),val(x,"categoryId"),val(x,"threshold"),val(x,"thresholdAlerted")=="1",val(x,"overspendAlerted")=="1"});for(auto& x:j.at("expenses").items())expenses_.push_back({val(x,"id"),val(x,"userId"),val(x,"amount"),val(x,"date"),val(x,"categoryId"),val(x,"description")});}
bool JsonFinanceRepository::flush()const{JsonValue j=JsonValue::object(),a=JsonValue::array(),b=JsonValue::array(),e=JsonValue::array();for(auto& x:cats_)a.items().push_back(obj(x));for(auto& x:budgets_)b.items().push_back(obj(x));for(auto& x:expenses_)e.items().push_back(obj(x));j["categories"]=a;j["budgets"]=b;j["expenses"]=e;auto t=path_;t+=".tmp";{std::ofstream o(t,std::ios::trunc);if(!o)return false;o<<j.dump(4)<<'\n';if(!o)return false;}if(!MoveFileExW(t.c_str(),path_.c_str(),MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)){std::error_code ec;std::filesystem::remove(t,ec);return false;}return true;}
std::vector<ExpenseCategoryRecord> JsonFinanceRepository::categories(const std::string& u)const{std::vector<ExpenseCategoryRecord> r;for(auto& x:cats_)if(x.userId==u)r.push_back(x);return r;}
bool JsonFinanceRepository::saveCategory(const ExpenseCategoryRecord& x){auto i=std::find_if(cats_.begin(),cats_.end(),[&](auto& a){return a.id==x.id&&a.userId==x.userId;});if(i==cats_.end())cats_.push_back(x);else *i=x;return flush();}
bool JsonFinanceRepository::deleteCategory(const std::string& id,const std::string& u){if(std::any_of(expenses_.begin(),expenses_.end(),[&](auto& e){return e.userId==u&&e.categoryId==id;}))return false;if(std::any_of(budgets_.begin(),budgets_.end(),[&](auto& b){return b.userId==u&&b.categoryId==id;}))return false;auto n=cats_.size();cats_.erase(std::remove_if(cats_.begin(),cats_.end(),[&](auto& x){return x.id==id&&x.userId==u&&!x.predefined;}),cats_.end());return n!=cats_.size()&&flush();}
std::vector<BudgetRecord> JsonFinanceRepository::budgets(const std::string& u)const{std::vector<BudgetRecord> r;for(auto& x:budgets_)if(x.userId==u)r.push_back(x);return r;}
bool JsonFinanceRepository::saveBudget(const BudgetRecord& x){auto i=std::find_if(budgets_.begin(),budgets_.end(),[&](auto& a){return a.id==x.id&&a.userId==x.userId;});if(i==budgets_.end())budgets_.push_back(x);else *i=x;return flush();}
bool JsonFinanceRepository::deleteBudget(const std::string& id,const std::string& u){auto n=budgets_.size();budgets_.erase(std::remove_if(budgets_.begin(),budgets_.end(),[&](auto& x){return x.id==id&&x.userId==u;}),budgets_.end());return n!=budgets_.size()&&flush();}
std::vector<ExpenseRecord> JsonFinanceRepository::expenses(const std::string& u)const{std::vector<ExpenseRecord> r;for(auto& x:expenses_)if(x.userId==u)r.push_back(x);return r;}
bool JsonFinanceRepository::saveExpense(const ExpenseRecord& x){auto i=std::find_if(expenses_.begin(),expenses_.end(),[&](auto& a){return a.id==x.id&&a.userId==x.userId;});if(i==expenses_.end())expenses_.push_back(x);else *i=x;return flush();}
bool JsonFinanceRepository::deleteExpense(const std::string& id,const std::string& u){auto n=expenses_.size();expenses_.erase(std::remove_if(expenses_.begin(),expenses_.end(),[&](auto& x){return x.id==id&&x.userId==u;}),expenses_.end());return n!=expenses_.size()&&flush();}
