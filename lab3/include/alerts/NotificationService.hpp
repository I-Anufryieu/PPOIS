#pragma once

#include "Alert.hpp"
#include "Notification.hpp"
#include "Subscriber.hpp"
#include "Types.hpp"

#include <cstddef>
#include <vector>

class NotificationService {
public:
    std::vector<Notification> prepare(const Alert& alert,
                                      const Subscriber& subscriber,
                                      Timestamp now) const;
    std::size_t notify(const Alert& alert, const Subscriber& subscriber,
                       Timestamp now);
    std::size_t notify_all(const Alert& alert,
                           const std::vector<Subscriber>& subscribers,
                           Timestamp now);

    std::size_t size() const;
    std::size_t delivered_count() const;
    std::size_t failed_count() const;
    bool empty() const;
    void clear();
    const std::vector<Notification>& sent() const;

private:
    bool accepts(const Alert& alert, const Subscriber& subscriber) const;

    std::vector<Notification> sent_;
};
