#pragma once
#include "IRepository.h"
#include "../models/User.h"

class IUserRepository : public IRepository<User> {
public:
    ~IUserRepository() override = default;
    virtual std::optional<User> findByEmail(const std::string& email) const = 0;
};
