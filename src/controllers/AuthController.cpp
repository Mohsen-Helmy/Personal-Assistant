#include "AuthController.h"
#include "util/Validation.h"
#include <random>
#include <sstream>
AuthController::AuthController(IUserRepository& u,const PasswordHasher& h):users_(u),hasher_(h){}
bool AuthController::registerUser(const std::string& rawName,const std::string& rawEmail,const std::string& pass,std::string& msg){
 const std::string name=validation::trim(rawName),email=validation::normalizeEmail(rawEmail);
 if(name.empty()){msg="Full name is required.";return false;}if(!validation::isEnglishAscii(name)){msg="Full name must use English characters only.";return false;}if(!validation::validEmail(email)){msg="Enter a valid email address.";return false;}if(!validation::validPassword(pass)){msg="Password must be at least 8 characters and contain a letter and a digit.";return false;}if(users_.findByEmail(email)){msg="This email is already registered.";return false;}
 std::random_device rd;std::mt19937_64 gen(rd());std::ostringstream id;id<<std::hex<<gen()<<gen();User user(id.str(),name,email,hasher_.hash(pass));if(!users_.add(user)){msg="Could not save the account.";return false;}msg="Account created successfully. You can now log in.";return true;
}
bool AuthController::login(const std::string& email,const std::string& pass,std::string& msg){auto user=users_.findByEmail(validation::normalizeEmail(email));if(!user||!hasher_.verify(pass,user->getPasswordHash())){msg="Incorrect email or password.";return false;}currentUser_=*user;msg="Login successful. Welcome, "+user->getFullName()+".";return true;}
bool AuthController::restoreSession(const std::string& id){auto user=users_.findById(id);if(!user)return false;currentUser_=*user;return true;}
void AuthController::logout(){currentUser_.reset();}bool AuthController::isLoggedIn()const{return currentUser_.has_value();}const User* AuthController::currentUser()const{return currentUser_?&*currentUser_:nullptr;}
void AuthController::refreshCurrentUser(){if(currentUser_){auto fresh=users_.findById(currentUser_->getId());if(fresh)currentUser_=*fresh;}}
