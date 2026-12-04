#include "NotificationService.hpp"

#include <utility>

namespace {

std::size_t count_status(const std::vector<Notification>& notifications,
                         NotificationStatus status) {
    std::size_t count = 0;
    for (const auto& notification : notifications) {
        if (notification.status() == status) {
            ++count;
        }
    }
    return count;
}

}

std::vector<Notification> NotificationService::prepare(
    const Alert& alert, const Subscriber& subscriber, Timestamp now) const {
    std::vector<Notification> prepared;
    if (!accepts(alert, subscriber)) {
        return prepared;
    }
    for (const auto& channel : subscriber.channels()) {
        if (channel.is_enabled()) {
            prepared.emplace_back(alert, subscriber.user(), channel, now);
        }
    }
    return prepared;
}

std::size_t NotificationService::notify(const Alert& alert,
                                        const Subscriber& subscriber,
                                        Timestamp now) {
    std::vector<Notification> prepared = prepare(alert, subscriber, now);
    for (auto& notification : prepared) {
        notification.mark_delivered(now);
        sent_.push_back(std::move(notification));
    }
    return prepared.size();
}

std::size_t NotificationService::notify_all(
    const Alert& alert, const std::vector<Subscriber>& subscribers,
    Timestamp now) {
    std::size_t total = 0;
    for (const auto& subscriber : subscribers) {
        total += notify(alert, subscriber, now);
    }
    return total;
}

std::size_t NotificationService::size() const {
    return sent_.size();
}

std::size_t NotificationService::delivered_count() const {
    return count_status(sent_, NotificationStatus::Delivered);
}

std::size_t NotificationService::failed_count() const {
    return count_status(sent_, NotificationStatus::Failed);
}

bool NotificationService::empty() const {
    return sent_.empty();
}

void NotificationService::clear() {
    sent_.clear();
}

const std::vector<Notification>& NotificationService::sent() const {
    return sent_;
}

bool NotificationService::accepts(const Alert& alert,
                                  const Subscriber& subscriber) const {
    if (!subscriber.can_receive(alert.level())) {
        return false;
    }
    return alert.region().empty() || subscriber.matches_region(alert.region());
}
