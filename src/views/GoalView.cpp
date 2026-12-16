#include "GoalView.h"
#include <iostream>
void GoalView::show(const std::vector<Goal>& goals,const std::vector<double>& progress)const{
 if(goals.empty()){std::cout<<"No goals found.\n";return;}
 for(size_t i=0;i<goals.size();++i){const auto& g=goals[i];std::cout<<"ID: "<<g.getId()<<" | "<<g.getTitle()<<" | Target: "<<g.getTargetDate()<<" | "<<toString(g.getStatus())<<" | Progress: "<<progress[i]<<"% | Linked tasks: "<<g.getTaskIds().size()<<"\n";}
}
void GoalView::message(const std::string& m)const{std::cout<<m<<'\n';}
