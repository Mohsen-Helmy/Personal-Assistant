#pragma once
#include "../storage/IFinanceRepository.h"
#include <string>
#include <vector>
class FinanceController {
 IFinanceRepository& repo_;
public: explicit FinanceController(IFinanceRepository& r):repo_(r){}
 std::vector<ExpenseCategoryRecord> categories(const std::string& u)const{return repo_.categories(u);} std::vector<BudgetRecord> budgets(const std::string& u)const{return repo_.budgets(u);} std::vector<ExpenseRecord> expenses(const std::string& u)const{return repo_.expenses(u);}
 bool addCategory(const ExpenseCategoryRecord&,std::string&); bool renameCategory(const ExpenseCategoryRecord&,std::string&); bool deleteCategory(const std::string&,const std::string&,std::string&);
 bool saveBudget(const BudgetRecord&,std::string&); bool deleteBudget(const std::string&,const std::string&,std::string&); bool saveExpense(const ExpenseRecord&,std::string&); bool deleteExpense(const std::string&,const std::string&,std::string&);
 std::vector<std::string> collectAlerts(const std::string&); double spent(const std::string&,const BudgetRecord&)const; std::string budgetStatus(const std::string&,const BudgetRecord&)const;
};
