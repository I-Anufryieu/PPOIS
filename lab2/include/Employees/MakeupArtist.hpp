#pragma once

#include "Employee.hpp"

#include <string>

class MakeupArtist : public Employee {
public:
    MakeupArtist(int employee_id, std::string full_name, int birth_year, std::string phone,
                 std::string email, double salary, int hire_year, std::string specialization,
                 int completed_makeups);
    ~MakeupArtist() override = default;

    bool can_makeup(const std::string& specialization) const;
    void start_makeup(const std::string& actor_name);
    void finish_makeup();
    void change_specialization(const std::string& new_specialization);

    const std::string& get_specialization() const;
    int get_completed_makeups() const;
    bool is_available() const;
    const std::string& get_current_actor() const;

private:
    std::string specialization_;
    int completed_makeups_;
    bool is_available_ = true;
    std::string current_actor_;
};
