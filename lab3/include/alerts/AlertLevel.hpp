#pragma once

#include "Enums.hpp"

#include <string>

class AlertLevel {
public:
    AlertLevel(AlertSeverity severity, std::string label);

    int priority() const;
    bool is_at_least(const AlertLevel& other) const;
    bool is_critical() const;
    std::string describe() const;

    AlertSeverity severity() const;
    const std::string& label() const;

private:
    AlertSeverity severity_;
    std::string label_;
};
