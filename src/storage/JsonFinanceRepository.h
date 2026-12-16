#pragma once
#include "IFinanceRepository.h"
#include <filesystem>
class JsonFinanceRepository final:public IFinanceRepository {
 std::filesystem::path path_; std::vector<ExpenseCategoryRecord> cats_; std::vector<BudgetRecord> budgets_; std::vector<ExpenseRecord> expenses_; void load(); bool flush()const;
public: explicit JsonFinanceRepository(std::filesystem::path); std::vector<ExpenseCategoryRecord> categories(const std::string&)const override; bool saveCategory(const ExpenseCategoryRecord&)override; bool deleteCategory(const std::string&,const std::string&)override; std::vector<BudgetRecord> budgets(const std::string&)const override; bool saveBudget(const BudgetRecord&)override; bool deleteBudget(const std::string&,const std::string&)override; std::vector<ExpenseRecord> expenses(const std::string&)const override; bool saveExpense(const ExpenseRecord&)override; bool deleteExpense(const std::string&,const std::string&)override;
};
