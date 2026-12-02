#pragma once

#include "Employee.hpp"

#include <string>

class Usher : public Employee {
public:
    Usher(int employee_id, std::string full_name, int birth_year, std::string phone,
          std::string email, double salary, int hire_year, std::string section,
          int checked_tickets);
    ~Usher() override = default;

    void start_duty();
    void end_duty();
    bool can_check_ticket(const std::string& section) const;
    void check_ticket();

    const std::string& get_section() const;
    int get_checked_tickets() const;
    bool is_on_duty() const;

private:
    std::string section_;
    int checked_tickets_;
    bool is_on_duty_ = false;
};
