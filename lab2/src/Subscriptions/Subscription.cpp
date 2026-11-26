#include "Subscription.hpp"

#include "TheatreException.hpp"

#include <utility>

Subscription::Subscription(int subscription_id, std::string holder_name,
                           const SubscriptionPlan& plan, int purchased_day)
    : subscription_id_(subscription_id), holder_name_(std::move(holder_name)), plan_(plan),
      visits_left_(plan.get_visit_count()), purchased_day_(purchased_day) {
    if (subscription_id_ <= 0) {
        throw TheatreException("Идентификатор абонемента должен быть положительным");
    }
    if (holder_name_.empty()) {
        throw TheatreException("Имя владельца абонемента не может быть пустым");
    }
    if (purchased_day_ < 0) {
        throw TheatreException("День покупки абонемента не может быть отрицательным");
    }
}

void Subscription::use_visit() {
    if (!is_active_) {
        throw TheatreException("Абонемент неактивен");
    }
    if (visits_left_ <= 0) {
        throw TheatreException("Визиты абонемента исчерпаны");
    }
    --visits_left_;
}

void Subscription::renew() {
    if (!is_active_) {
        throw TheatreException("Нельзя продлить неактивный абонемент");
    }
    visits_left_ = plan_.get_visit_count();
}

void Subscription::deactivate() {
    if (!is_active_) {
        throw TheatreException("Абонемент уже неактивен");
    }
    is_active_ = false;
}

bool Subscription::has_visits() const {
    return visits_left_ > 0;
}

bool Subscription::is_valid_on(int day) const {
    if (day < 0) {
        throw TheatreException("День не может быть отрицательным");
    }
    if (!is_active_) {
        return false;
    }
    if (day < purchased_day_) {
        return false;
    }
    int days_since_purchase = day - purchased_day_;
    return plan_.is_valid_for(days_since_purchase);
}

int Subscription::get_subscription_id() const {
    return subscription_id_;
}

const std::string& Subscription::get_holder_name() const {
    return holder_name_;
}

const SubscriptionPlan& Subscription::get_plan() const {
    return plan_;
}

int Subscription::get_visits_left() const {
    return visits_left_;
}

bool Subscription::is_active() const {
    return is_active_;
}

int Subscription::get_purchased_day() const {
    return purchased_day_;
}
