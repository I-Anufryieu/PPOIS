#pragma once

#include "Alert.hpp"
#include "AlertChannel.hpp"
#include "Enums.hpp"
#include "Types.hpp"
#include "User.hpp"

#include <string>

class Notification {
public:
    Notification(Alert alert, User recipient, AlertChannel channel,
                 Timestamp created_at);

    bool is_pending() const;
    bool is_delivered() const;
    bool is_failed() const;
    void mark_delivered(Timestamp delivered_at);
    void mark_failed(std::string reason);
    std::string describe() const;

    const Alert& alert() const;
    const User& recipient() const;
    const AlertChannel& channel() const;
    Timestamp created_at() const;
    Timestamp delivered_at() const;
    const std::string& failure_reason() const;
    NotificationStatus status() const;
    int attempts() const;

private:
    Alert alert_;
    User recipient_;
    AlertChannel channel_;
    Timestamp created_at_;
    Timestamp delivered_at_{};
    std::string failure_reason_;
    NotificationStatus status_;
    int attempts_ = 0;
};
