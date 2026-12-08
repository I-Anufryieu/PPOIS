#pragma once

#include "Alert.hpp"
#include "NotificationService.hpp"
#include "Subscriber.hpp"
#include "Types.hpp"

#include <cstddef>
#include <string>
#include <vector>

class SubscriptionService {
public:
    SubscriptionService() = default;

    bool add_subscriber(const Subscriber& subscriber);
    bool remove_subscriber(const std::string& user_id);
    const Subscriber* find(const std::string& user_id) const;
    std::size_t subscriber_count() const;
    const std::vector<Subscriber>& subscribers() const;
    std::vector<const Subscriber*> matching(const Alert& alert) const;

    std::size_t broadcast(const Alert& alert, Timestamp now);
    std::size_t broadcast(const std::vector<Alert>& alerts, Timestamp now);

    const NotificationService& notifications() const;
    void clear_notifications();
    std::size_t delivered_count() const;
    std::size_t failed_count() const;

private:
    std::vector<Subscriber> subscribers_;
    NotificationService notifications_;
};
