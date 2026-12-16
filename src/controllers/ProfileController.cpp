#include "ProfileController.h"
#include "util/Validation.h"
ProfileController::ProfileController(IUserRepository& u,const PasswordHasher& h):users_(u),hasher_(h){}
bool ProfileController::updateProfile(const std::string& id,const std::string& rawName,const std::string& rawEmail,const std::string& rawCurrency,std::string& msg){
 std::string name=validation::trim(rawName),email=validation::normalizeEmail(rawEmail),currency=validation::trim(rawCurrency);
 auto user=users_.findById(id);if(!user){msg="User account was not found.";return false;}
 // An empty field means "keep the current value".
 if(name.empty())name=user->getFullName();
 if(email.empty())email=user->getEmail();
 if(currency.empty())currency=user->getCurrency();
 if(!validation::isEnglishAscii(name)){msg="Full name must use English characters only.";return false;}if(!validation::validEmail(email)){msg="Enter a valid email address.";return false;}if(!validation::validCurrency(currency)){msg="Currency must be 3 letters (e.g. EGP).";return false;}for(char& c:currency)c=static_cast<char>(std::toupper(static_cast<unsigned char>(c)));auto other=users_.findByEmail(email);if(other&&other->getId()!=id){msg="This email is already used by another account.";return false;}user->updateProfile(name,email,currency);if(!users_.update(*user)){msg="Could not update profile.";return false;}msg="Profile updated successfully.";return true;
}
bool ProfileController::changePassword(const std::string& id,const std::string& oldP,const std::string& newP,std::string& msg){
 auto user=users_.findById(id);if(!user){msg="User account was not found.";return false;}if(!hasher_.verify(oldP,user->getPasswordHash())){msg="Current password is incorrect.";return false;}if(!validation::validPassword(newP)){msg="New password must be at least 8 characters and contain a letter and a digit.";return false;}user->setPasswordHash(hasher_.hash(newP));if(!users_.update(*user)){msg="Could not change password.";return false;}msg="Password changed successfully.";return true;
}
