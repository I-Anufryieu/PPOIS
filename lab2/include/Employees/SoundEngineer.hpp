#pragma once

#include "Employee.hpp"

#include <string>

class SoundEngineer : public Employee {
public:
    SoundEngineer(int employee_id, std::string full_name, int birth_year, std::string phone,
                  std::string email, double salary, int hire_year, int certification_level);
    ~SoundEngineer() override = default;

    bool can_handle(int required_level) const;
    void upgrade_certification();
    void start_session(const std::string& performance_title);
    void finish_session();

    int get_certification_level() const;
    bool is_available() const;
    const std::string& get_current_session() const;

private:
    int certification_level_;
    bool is_available_ = true;
    std::string current_session_;
};
