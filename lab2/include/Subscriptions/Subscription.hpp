#pragma once

#include "SubscriptionPlan.hpp"

#include <string>

class Subscription {
public:
    Subscription(int subscription_id, std::string holder_name, const SubscriptionPlan& plan,
                 int purchased_day);
    ~Subscription() = default;

    void use_visit();
    void renew();
    void deactivate();
    bool has_visits() const;
    bool is_valid_on(int day) const;

    int get_subscription_id() const;
    const std::string& get_holder_name() const;
    const SubscriptionPlan& get_plan() const;
    int get_visits_left() const;
    bool is_active() const;
    int get_purchased_day() const;

private:
    int subscription_id_;
    std::string holder_name_;
    SubscriptionPlan plan_;
    int visits_left_;
    bool is_active_ = true;
    int purchased_day_;
};
