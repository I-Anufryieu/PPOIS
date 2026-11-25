#pragma once

#include "Employee.hpp"

#include <string>

class Actor : public Employee {
public:
    Actor(int employee_id, std::string full_name, int birth_year, std::string phone,
          std::string email, double salary, int hire_year, std::string voice_type,
          int experience_years, int height_cm);
    ~Actor() override = default;

    bool can_play_role(const std::string& role_name, int min_height_cm) const;
    void take_role(const std::string& role_name);
    void finish_role();
    void add_experience(int years);

    const std::string& get_voice_type() const;
    int get_experience_years() const;
    int get_height_cm() const;
    bool is_available() const;
    const std::string& get_current_role() const;

private:
    std::string voice_type_;
    int experience_years_;
    int height_cm_;
    bool is_available_ = true;
    std::string current_role_;
};
