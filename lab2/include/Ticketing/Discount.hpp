#pragma once

#include <string>

class Discount {
public:
    Discount(std::string name, int percent, int min_age);
    ~Discount() = default;

    double apply_to(double price) const;
    void activate();
    void deactivate();
    bool is_applicable(int age) const;
    void change_percent(int percent);

    const std::string& get_name() const;
    int get_percent() const;
    bool is_active() const;
    int get_min_age() const;

private:
    std::string name_;
    int percent_;
    bool is_active_ = true;
    int min_age_;
};
