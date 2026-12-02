#pragma once

#include "Employee.hpp"

#include <string>

class LightingEngineer : public Employee {
public:
    LightingEngineer(int employee_id, std::string full_name, int birth_year, std::string phone,
                     std::string email, double salary, int hire_year, int prepared_schemes);
    ~LightingEngineer() override = default;

    bool supports_scene(int required_schemes) const;
    void add_scheme();
    void prepare_scheme(const std::string& scheme_name);
    void release_scheme();

    int get_prepared_schemes() const;
    bool is_available() const;
    const std::string& get_current_scheme() const;

private:
    int prepared_schemes_;
    bool is_available_ = true;
    std::string current_scheme_;
};
