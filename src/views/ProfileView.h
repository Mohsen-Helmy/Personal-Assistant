#pragma once
#include "../models/User.h"
#include <string>
class ProfileView {public:void display(const User&)const;std::string readLine(const std::string&)const;void showMessage(const std::string&)const;};
