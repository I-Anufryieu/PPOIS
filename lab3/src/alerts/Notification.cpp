#include "Notification.hpp"

#include "WeatherExceptions.hpp"

#include <utility>

Notification::Notification(Alert alert, User recipient, AlertChannel channel,
                           Timestamp created_at)
    : alert_(std::move(alert)), recipient_(std::move(recipient)),
      channel_(std::move(channel)), created_at_(created_at),
      status_(NotificationStatus::Pending) {}

bool Notification::is_pending() const {
    return status_ == NotificationStatus::Pending;
}

bool Notification::is_delivered() const {
    return status_ == NotificationStatus::Delivered;
}

bool Notification::is_failed() const {
    return status_ == NotificationStatus::Failed;
}

void Notification::mark_delivered(Timestamp delivered_at) {
    if (status_ != NotificationStatus::Pending) {
        throw InvalidAlertException("Уведомление уже обработано");
    }
    if (delivered_at < created_at_) {
        throw InvalidAlertException(
            "Время доставки раньше создания уведомления");
    }
    delivered_at_ = delivered_at;
    status_ = NotificationStatus::Delivered;
}

void Notification::mark_failed(std::string reason) {
    if (status_ != NotificationStatus::Pending) {
        throw InvalidAlertException("Уведомление уже обработано");
    }
    if (reason.empty()) {
        throw InvalidAlertException(
            "Причина ошибки доставки не может быть пустой");
    }
    failure_reason_ = std::move(reason);
    status_ = NotificationStatus::Failed;
    ++attempts_;
}

std::string Notification::describe() const {
    return to_string(channel_.type()) + " to " + recipient_.name() + ": " +
           alert_.title() + " (" + to_string(status_) + ")";
}

const Alert& Notification::alert() const {
    return alert_;
}

const User& Notification::recipient() const {
    return recipient_;
}

const AlertChannel& Notification::channel() const {
    return channel_;
}

Timestamp Notification::created_at() const {
    return created_at_;
}

Timestamp Notification::delivered_at() const {
    if (status_ != NotificationStatus::Delivered) {
        throw InvalidAlertException("Уведомление ещё не доставлено");
    }
    return delivered_at_;
}

const std::string& Notification::failure_reason() const {
    return failure_reason_;
}

NotificationStatus Notification::status() const {
    return status_;
}

int Notification::attempts() const {
    return attempts_;
}
