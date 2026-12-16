#pragma once
#include "../models/Finance.h"
#include <vector>
#include <string>
class IFinanceRepository {
public: virtual ~IFinanceRepository()=default;
 virtual std::vector<ExpenseCategoryRecord> categories(const std::string&)const=0;
 virtual bool saveCategory(const ExpenseCategoryRecord&)=0; virtual bool deleteCategory(const std::string&,const std::string&)=0;
 virtual std::vector<BudgetRecord> budgets(const std::string&)const=0; virtual bool saveBudget(const BudgetRecord&)=0; virtual bool deleteBudget(const std::string&,const std::string&)=0;
 virtual std::vector<ExpenseRecord> expenses(const std::string&)const=0; virtual bool saveExpense(const ExpenseRecord&)=0; virtual bool deleteExpense(const std::string&,const std::string&)=0;
};
