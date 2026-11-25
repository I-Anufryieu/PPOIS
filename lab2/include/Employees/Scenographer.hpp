#pragma once

#include "Employee.hpp"

#include <string>

class Scenographer : public Employee {
public:
    Scenographer(int employee_id, std::string full_name, int birth_year, std::string phone,
                 std::string email, double salary, int hire_year, std::string specialization,
                 int portfolio_size);
    ~Scenographer() override = default;

    bool can_design(const std::string& specialization) const;
    void add_work(const std::string& title);
    void start_project(const std::string& title);
    void finish_project();

    const std::string& get_specialization() const;
    int get_portfolio_size() const;
    bool is_available() const;
    const std::string& get_current_project() const;

private:
    std::string specialization_;
    int portfolio_size_;
    bool is_available_ = true;
    std::string current_project_;
};
