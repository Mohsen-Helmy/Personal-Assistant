#pragma once
#include <string>
struct ExpenseCategoryRecord { std::string id,userId,name; bool predefined=false; };
struct BudgetRecord { std::string id,userId,name,amount,period,startDate,endDate,categoryId,threshold; bool thresholdAlerted=false,overspendAlerted=false; };
struct ExpenseRecord { std::string id,userId,amount,date,categoryId,description; };
