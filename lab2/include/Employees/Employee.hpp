#pragma once

#include "Person.hpp"

#include <string>

class Employee : public Person {
public:
    Employee(int employee_id, std::string full_name, int birth_year, std::string phone,
             std::string email, std::string position, double salary, int hire_year);
    ~Employee() override = default;

    void start_shift();
    void end_shift();
    void raise_salary(double percent);
    double calculate_annual_salary() const;
    int calculate_years_of_service(int current_year) const;

    int get_employee_id() const;
    const std::string& get_position() const;
    double get_salary() const;
    int get_hire_year() const;
    bool is_on_shift() const;

private:
    int employee_id_;
    std::string position_;
    double salary_;
    int hire_year_;
    bool is_on_shift_ = false;
};
