#pragma once
#include "IUserRepository.h"
#include <filesystem>
class JsonUserRepository final : public IUserRepository {
    std::filesystem::path filePath_;
    std::vector<User> readAll() const;
    bool writeAll(const std::vector<User>& users) const;
public:
    explicit JsonUserRepository(std::filesystem::path filePath);
    bool add(const User& user) override;
    std::optional<User> findByEmail(const std::string& email) const override;
    std::optional<User> findById(const std::string& id) const override;
    bool update(const User& user) override;
    std::vector<User> findAll() const override;
};
