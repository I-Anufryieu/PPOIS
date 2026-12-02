#pragma once

#include "Employee.hpp"

#include <string>

class Administrator : public Employee {
public:
    Administrator(int employee_id, std::string full_name, int birth_year, std::string phone,
                  std::string email, double salary, int hire_year, int managed_halls);
    ~Administrator() override = default;

    bool can_manage_halls(int required_halls) const;
    void assign_task(const std::string& task);
    void complete_task();
    void add_hall();

    int get_managed_halls() const;
    bool is_available() const;
    const std::string& get_current_task() const;

private:
    int managed_halls_;
    bool is_available_ = true;
    std::string current_task_;
};
