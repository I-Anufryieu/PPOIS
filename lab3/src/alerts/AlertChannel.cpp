#include "AlertChannel.hpp"

#include "WeatherExceptions.hpp"

#include <utility>

AlertChannel::AlertChannel(ChannelType type, std::string destination,
                           bool enabled)
    : type_(type), destination_(std::move(destination)), enabled_(enabled) {
    if (destination_.empty()) {
        throw InvalidAlertException(
            "Адрес канала оповещения не может быть пустым");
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
    return to_string(type_) + ": " + destination_ + " (" +
           (enabled_ ? "enabled" : "disabled") + ")";
}

ChannelType AlertChannel::type() const {
    return type_;
}

const std::string& AlertChannel::destination() const {
    return destination_;
}
