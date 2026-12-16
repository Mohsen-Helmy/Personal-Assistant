#include "User.h"
#include <utility>
User::User(std::string id,std::string name,std::string email,std::string hash,std::string currency):userId_(std::move(id)),fullName_(std::move(name)),email_(std::move(email)),passwordHash_(std::move(hash)),currency_(std::move(currency)){}
const std::string& User::getId()const{return userId_;}
const std::string& User::getFullName()const{return fullName_;}
const std::string& User::getEmail()const{return email_;}
const std::string& User::getPasswordHash()const{return passwordHash_;}
const std::string& User::getCurrency()const{return currency_;}
void User::updateProfile(const std::string& n,const std::string& e,const std::string& c){fullName_=n;email_=e;currency_=c;}
void User::setPasswordHash(const std::string& h){passwordHash_=h;}
