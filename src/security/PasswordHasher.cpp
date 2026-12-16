#include "PasswordHasher.h"
#include <array>
#include <iomanip>
#include <sstream>
#include <vector>
#include <stdexcept>
#include <windows.h>
#include <bcrypt.h>

namespace {
constexpr int ITERATIONS=200000;
std::string toHex(const unsigned char* p,size_t n){std::ostringstream s;for(size_t i=0;i<n;++i)s<<std::hex<<std::setw(2)<<std::setfill('0')<<(int)p[i];return s.str();}
std::vector<unsigned char> fromHex(const std::string& s){if(s.size()%2)return {};std::vector<unsigned char> v;for(size_t i=0;i<s.size();i+=2)v.push_back((unsigned char)std::stoul(s.substr(i,2),nullptr,16));return v;}
bool derive(const std::string& password,const std::vector<unsigned char>& salt,unsigned char* out,size_t n){
 BCRYPT_ALG_HANDLE alg=nullptr;
 if(BCryptOpenAlgorithmProvider(&alg,BCRYPT_SHA256_ALGORITHM,nullptr,BCRYPT_ALG_HANDLE_HMAC_FLAG)<0)return false;
 const auto status=BCryptDeriveKeyPBKDF2(alg,(PUCHAR)password.data(),(ULONG)password.size(),(PUCHAR)salt.data(),(ULONG)salt.size(),ITERATIONS,out,(ULONG)n,0);
 BCryptCloseAlgorithmProvider(alg,0);
 return status>=0;
}
}
std::string PasswordHasher::hash(const std::string& password)const{
 std::vector<unsigned char> salt(16);std::array<unsigned char,32> key{};
 if(BCryptGenRandom(nullptr,salt.data(),(ULONG)salt.size(),BCRYPT_USE_SYSTEM_PREFERRED_RNG)<0)throw std::runtime_error("Secure random generation failed");

 if(!derive(password,salt,key.data(),key.size()))throw std::runtime_error("Password hashing failed");
 return "pbkdf2-sha256$"+std::to_string(ITERATIONS)+"$"+toHex(salt.data(),salt.size())+"$"+toHex(key.data(),key.size());
}
bool PasswordHasher::verify(const std::string& password,const std::string& stored)const{
 try{std::stringstream ss(stored);std::string alg,it,saltText,keyText;std::getline(ss,alg,'$');std::getline(ss,it,'$');std::getline(ss,saltText,'$');std::getline(ss,keyText,'$');if(alg!="pbkdf2-sha256"||std::stoi(it)!=ITERATIONS)return false;
 auto salt=fromHex(saltText),expected=fromHex(keyText);if(salt.size()!=16||expected.size()!=32)return false;std::array<unsigned char,32> actual{};if(!derive(password,salt,actual.data(),actual.size()))return false;unsigned char diff=0;for(size_t i=0;i<actual.size();++i)diff|=actual[i]^expected[i];return diff==0;
 }catch(...){return false;}
}
