#pragma once
#include "../storage/IUserRepository.h"
#include "../security/PasswordHasher.h"
class ProfileController {
 IUserRepository& users_;const PasswordHasher& hasher_;
public:
 ProfileController(IUserRepository&,const PasswordHasher&);
 bool updateProfile(const std::string&,const std::string&,const std::string&,const std::string&,std::string&);
 bool changePassword(const std::string&,const std::string&,const std::string&,std::string&);
};
