#include "FinanceView.h"
#include <iostream>
void FinanceView::showCategories(const std::vector<ExpenseCategoryRecord>& v)const{std::cout<<"\n--- Expense Categories ---\n";for(auto& x:v)std::cout<<x.id<<" | "<<x.name<<(x.predefined?" (Predefined)":"")<<'\n';if(v.empty())std::cout<<"No categories.\n";}
void FinanceView::showBudgets(const std::vector<BudgetRecord>& v)const{std::cout<<"\n--- Budgets ---\n";for(auto& x:v)std::cout<<x.id<<" | "<<x.name<<" | "<<x.amount<<" | "<<x.period<<" | "<<x.startDate<<" to "<<x.endDate<<" | category: "<<(x.categoryId.empty()?"All":x.categoryId)<<" | alert: "<<x.threshold<<"%\n";if(v.empty())std::cout<<"No budgets.\n";}
void FinanceView::showExpenses(const std::vector<ExpenseRecord>& v)const{std::cout<<"\n--- Expenses ---\n";for(auto& x:v)std::cout<<x.id<<" | "<<x.date<<" | "<<x.amount<<" | category: "<<x.categoryId<<" | "<<x.description<<'\n';if(v.empty())std::cout<<"No expenses.\n";}
