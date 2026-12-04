#include "AlertLevel.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <string>
#include <utility>

namespace {

int priority_of(AlertSeverity severity) {
    switch (severity) {
        case AlertSeverity::Info:
            return 1;
        case AlertSeverity::Advisory:
            return 2;
        case AlertSeverity::Watch:
            return 3;
        case AlertSeverity::Warning:
            return 4;
        case AlertSeverity::Emergency:
            return 5;
    }
    return 0;
}

}

AlertLevel::AlertLevel(AlertSeverity severity, std::string label)
    : severity_(severity), label_(std::move(label)) {
    if (label_.empty()) {
        throw InvalidAlertException("Название уровня тревоги не может быть пустым");
    }
}

int AlertLevel::priority() const {
    return priority_of(severity_);
}

bool AlertLevel::is_at_least(const AlertLevel& other) const {
    return priority() >= other.priority();
}

bool AlertLevel::is_critical() const {
    return priority() >= priority_of(AlertSeverity::Warning);
}

std::string AlertLevel::describe() const {
    return std::to_string(priority()) + "/" + std::to_string(MAX_ALERT_PRIORITY) +
           " " + to_string(severity_) + ": " + label_;
}

AlertSeverity AlertLevel::severity() const {
    return severity_;
}

const std::string& AlertLevel::label() const {
    return label_;
}
