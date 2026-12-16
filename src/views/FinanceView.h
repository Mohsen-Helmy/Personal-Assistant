#pragma once
#include "../models/Finance.h"
#include <vector>
class FinanceView { public: void showCategories(const std::vector<ExpenseCategoryRecord>&)const; void showBudgets(const std::vector<BudgetRecord>&)const; void showExpenses(const std::vector<ExpenseRecord>&)const; };
