#include "AlertChannel.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <utility>

AlertChannel::AlertChannel(ChannelType type, std::string destination,
                           bool enabled, int priority, int retry_limit)
    : type_(type), destination_(std::move(destination)), enabled_(enabled),
      priority_(priority), retry_limit_(retry_limit) {
    if (destination_.empty()) {
        throw InvalidAlertException(
            "Адрес канала оповещения не может быть пустым");
    }
    if (priority_ < MIN_ALERT_PRIORITY || priority_ > MAX_ALERT_PRIORITY) {
        throw InvalidAlertException(
            "Приоритет канала оповещения вне допустимого диапазона");
    }
    if (retry_limit_ < 0) {
        throw InvalidAlertException(
            "Лимит повторов канала оповещения не может быть отрицательным");
    }
}

bool AlertChannel::is_enabled() const {
    return enabled_;
}

void AlertChannel::enable() {
    enabled_ = true;
}

void AlertChannel::disable() {
    enabled_ = false;
}

std::string AlertChannel::describe() const {
    std::string text = to_string(type_) + ": " + destination_ + " (" +
                       (enabled_ ? "enabled" : "disabled") + ")";
    if (priority_ != 1 || retry_limit_ != 3) {
        text += ", priority " + std::to_string(priority_) + ", retries " +
                std::to_string(retry_limit_);
    }
    return text;
}

ChannelType AlertChannel::type() const {
    return type_;
}

const std::string& AlertChannel::destination() const {
    return destination_;
}

int AlertChannel::priority() const {
    return priority_;
}

int AlertChannel::retry_limit() const {
    return retry_limit_;
}
