#include "util/Console.h"
#include "ProfileView.h"
#include <iostream>
void ProfileView::display(const User& u)const{std::cout<<"\n--- Profile ---\nName: "<<u.getFullName()<<"\nEmail: "<<u.getEmail()<<"\nCurrency: "<<u.getCurrency()<<"\n";}
std::string ProfileView::readLine(const std::string& p)const{return console::readLine(p);}
void ProfileView::showMessage(const std::string& m)const{std::cout<<m<<'\n';}
