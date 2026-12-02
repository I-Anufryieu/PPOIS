#include "SubscriptionPlan.hpp"

#include "TheatreException.hpp"

#include <utility>

SubscriptionPlan::SubscriptionPlan(std::string name, int visit_count, double base_price,
                                   int validity_days)
    : name_(std::move(name)), visit_count_(visit_count), base_price_(base_price),
      validity_days_(validity_days) {
    if (name_.empty()) {
        throw TheatreException("Название абонемента не может быть пустым");
    }
    if (visit_count_ <= 0) {
        throw TheatreException("Количество визитов должно быть положительным");
    }
    if (base_price_ <= 0.0) {
        throw TheatreException("Цена абонемента должна быть положительной");
    }
    if (validity_days_ <= 0) {
        throw TheatreException("Срок действия абонемента должен быть положительным");
    }
}

double SubscriptionPlan::calculate_price(int visits) const {
    if (visits <= 0) {
        throw TheatreException("Количество визитов должно быть положительным");
    }
    if (visits > visit_count_) {
        throw TheatreException("Количество визитов превышает план абонемента");
    }
    return base_price_ * visits / visit_count_;
}

bool SubscriptionPlan::is_valid_for(int days) const {
    if (days < 0) {
        throw TheatreException("Количество дней не может быть отрицательным");
    }
    return days <= validity_days_;
}

const std::string& SubscriptionPlan::get_name() const {
    return name_;
}

int SubscriptionPlan::get_visit_count() const {
    return visit_count_;
}

double SubscriptionPlan::get_base_price() const {
    return base_price_;
}

int SubscriptionPlan::get_validity_days() const {
    return validity_days_;
}
