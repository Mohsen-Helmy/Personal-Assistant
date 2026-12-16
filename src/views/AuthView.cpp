#include "util/Console.h"
#include "AuthView.h"
#include <iostream>
void AuthView::showLoggedOutMenu()const{std::cout<<"\n=== Personal Assistant ===\n1. Register\n2. Log in\n0. Exit\nChoice: ";}
void AuthView::showLoggedInMenu(const std::string& n)const{std::cout<<"\n=== Welcome, "<<n<<" ===\n1. View profile\n2. Edit profile\n3. Change password\n4. Manage schedule\n5. Manage goals\n6. Financial management\n7. Reminders & notifications\n8. Dashboard\n9. Log out\n0. Exit\nChoice: ";}
std::string AuthView::readLine(const std::string& p)const{return console::readLine(p);}
void AuthView::showMessage(const std::string& m)const{std::cout<<m<<'\n';}
