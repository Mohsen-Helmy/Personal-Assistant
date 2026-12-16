#pragma once
#include <optional>
#include "../models/User.h"
#include "../storage/IUserRepository.h"
#include "../security/PasswordHasher.h"
class AuthController {
 IUserRepository& users_;const PasswordHasher& hasher_;std::optional<User> currentUser_;

public:
 AuthController(IUserRepository&,const PasswordHasher&);
 bool registerUser(const std::string&,const std::string&,const std::string&,std::string&);
 bool login(const std::string&,const std::string&,std::string&);
 bool restoreSession(const std::string&);
 void logout();bool isLoggedIn()const;const User* currentUser()const;void refreshCurrentUser();
};
