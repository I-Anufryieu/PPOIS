#pragma once

#include <string>

class PriceCategory {
public:
    PriceCategory(std::string name, double base_price);
    ~PriceCategory() = default;

    double calculate_for_multiplier(double multiplier) const;
    void change_base_price(double price);

    const std::string& get_name() const;
    double get_base_price() const;

private:
    std::string name_;
    double base_price_;
};
