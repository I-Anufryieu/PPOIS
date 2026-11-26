#pragma once

#include <string>

class SubscriptionPlan {
public:
    SubscriptionPlan(std::string name, int visit_count, double base_price, int validity_days);
    ~SubscriptionPlan() = default;

    double calculate_price(int visits) const;
    bool is_valid_for(int days) const;

    const std::string& get_name() const;
    int get_visit_count() const;
    double get_base_price() const;
    int get_validity_days() const;

private:
    std::string name_;
    int visit_count_;
    double base_price_;
    int validity_days_;
};
