#pragma once

#include "Types.hpp"

#include <string>

class User {
public:
    User(std::string id, std::string name, std::string email,
         std::string phone = "", Timestamp created_at = Timestamp{},
         bool is_active = true);

    std::string describe() const;

    const std::string& id() const;
    const std::string& name() const;
    const std::string& email() const;
    const std::string& phone() const;
    Timestamp created_at() const;
    bool is_active() const;

private:
    std::string id_;
    std::string name_;
    std::string email_;
    std::string phone_;
    Timestamp created_at_;
    bool is_active_;
};
