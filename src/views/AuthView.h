#pragma once
#include <string>
class AuthView {public:void showLoggedOutMenu()const;void showLoggedInMenu(const std::string&)const;std::string readLine(const std::string&)const;void showMessage(const std::string&)const;};
