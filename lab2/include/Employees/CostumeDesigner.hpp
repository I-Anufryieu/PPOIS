#pragma once

#include "Employee.hpp"

#include <string>

class CostumeDesigner : public Employee {
public:
    CostumeDesigner(int employee_id, std::string full_name, int birth_year, std::string phone,
                    std::string email, double salary, int hire_year, std::string style,
                    int created_costumes);
    ~CostumeDesigner() override = default;

    bool matches_style(const std::string& style) const;
    void start_costume(const std::string& performance_title);
    void finish_costume();
    void change_style(const std::string& new_style);

    const std::string& get_style() const;
    int get_created_costumes() const;
    bool is_available() const;
    const std::string& get_current_performance() const;

private:
    std::string style_;
    int created_costumes_;
    bool is_available_ = true;
    std::string current_performance_;
};
