#pragma once

#include "Actor.hpp"

#include <string>

class Role {
public:
    Role(std::string name, int min_height_cm, std::string required_voice_type, bool is_lead);
    ~Role() = default;

    bool is_suitable_for(const Actor& actor) const;
    std::string describe() const;

    const std::string& get_name() const;
    int get_min_height_cm() const;
    const std::string& get_required_voice_type() const;
    bool is_lead() const;

private:
    std::string name_;
    int min_height_cm_;
    std::string required_voice_type_;
    bool is_lead_;
};
