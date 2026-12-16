#pragma once
#include <optional>
#include <string>
#include <vector>

template <typename T>
class IRepository {
public:
    virtual ~IRepository() = default;
    virtual bool add(const T& item) = 0;
    virtual std::optional<T> findById(const std::string& id) const = 0;
    virtual bool update(const T& item) = 0;
    virtual std::vector<T> findAll() const = 0;
};
