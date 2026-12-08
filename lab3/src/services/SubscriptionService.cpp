#include "SubscriptionService.hpp"

bool SubscriptionService::add_subscriber(const Subscriber& subscriber) {
    if (find(subscriber.user().id()) != nullptr) {
        return false;
    }
    subscribers_.push_back(subscriber);
    return true;
}

bool SubscriptionService::remove_subscriber(const std::string& user_id) {
    for (auto it = subscribers_.begin(); it != subscribers_.end(); ++it) {
        if (it->user().id() == user_id) {
            subscribers_.erase(it);
            return true;
        }
    }
    return false;
}

const Subscriber* SubscriptionService::find(
    const std::string& user_id) const {
    for (const auto& subscriber : subscribers_) {
        if (subscriber.user().id() == user_id) {
            return &subscriber;
        }
    }
    return nullptr;
}

std::size_t SubscriptionService::subscriber_count() const {
    return subscribers_.size();
}

const std::vector<Subscriber>& SubscriptionService::subscribers() const {
    return subscribers_;
}

std::vector<const Subscriber*> SubscriptionService::matching(
    const Alert& alert) const {
    std::vector<const Subscriber*> result;
    for (const auto& subscriber : subscribers_) {
        if (!subscriber.can_receive(alert.level())) {
            continue;
        }
        if (!alert.region().empty() &&
            !subscriber.matches_region(alert.region())) {
            continue;
        }
        result.push_back(&subscriber);
    }
    return result;
}

std::size_t SubscriptionService::broadcast(const Alert& alert, Timestamp now) {
    return notifications_.notify_all(alert, subscribers_, now);
}

std::size_t SubscriptionService::broadcast(const std::vector<Alert>& alerts,
                                           Timestamp now) {
    std::size_t total = 0;
    for (const auto& alert : alerts) {
        total += broadcast(alert, now);
    }
    return total;
}

const NotificationService& SubscriptionService::notifications() const {
    return notifications_;
}

void SubscriptionService::clear_notifications() {
    notifications_.clear();
}

std::size_t SubscriptionService::delivered_count() const {
    return notifications_.delivered_count();
}

std::size_t SubscriptionService::failed_count() const {
    return notifications_.failed_count();
}
