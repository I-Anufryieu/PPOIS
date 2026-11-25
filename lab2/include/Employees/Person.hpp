#pragma once

#include <string>

class Person {
public:
    Person(std::string full_name, int birth_year, std::string phone, std::string email);
    virtual ~Person() = default;

    int calculate_age(int current_year) const;
    bool is_adult(int current_year) const;

    void change_phone(const std::string& new_phone);
    void change_email(const std::string& new_email);

    const std::string& get_full_name() const;
    int get_birth_year() const;
    const std::string& get_phone() const;
    const std::string& get_email() const;

private:
    std::string full_name_;
    int birth_year_;
    std::string phone_;
    std::string email_;
};
