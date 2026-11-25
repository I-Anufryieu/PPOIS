#pragma once

#include "Employee.hpp"

#include <string>

class Director : public Employee {
public:
    Director(int employee_id, std::string full_name, int birth_year, std::string phone,
             std::string email, double salary, int hire_year, std::string style,
             int directed_performances);
    ~Director() override = default;

    bool accepts_style(const std::string& style) const;
    void start_production(const std::string& title);
    void finish_production();
    void change_style(const std::string& new_style);

    const std::string& get_style() const;
    int get_directed_performances() const;
    bool is_available() const;
    const std::string& get_current_production() const;

private:
    std::string style_;
    int directed_performances_;
    bool is_available_ = true;
    std::string current_production_;
};
