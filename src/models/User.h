#pragma once
#include <string>
class User {
    std::string userId_, fullName_, email_, passwordHash_, currency_;
public:
    User() = default;
    User(std::string id, std::string name, std::string email, std::string passwordHash, std::string currency = "EGP");
    const std::string& getId() const;
    const std::string& getFullName() const;
    const std::string& getEmail() const;
    const std::string& getPasswordHash() const;
    const std::string& getCurrency() const;
    void updateProfile(const std::string& name, const std::string& email, const std::string& currency);
    void setPasswordHash(const std::string& hash);
};
