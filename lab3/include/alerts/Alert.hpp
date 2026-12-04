#pragma once

#include "AlertLevel.hpp"
#include "Types.hpp"

#include <string>

class Alert {
public:
    Alert(std::string id, AlertLevel level, std::string region,
          std::string title, std::string message, Timestamp issued_at,
          Timestamp expires_at, std::string source_rule_id = "");

    bool is_active(Timestamp now) const;
    bool is_expired(Timestamp now) const;
    bool is_critical() const;
    std::string describe() const;

    const std::string& id() const;
    const AlertLevel& level() const;
    const std::string& region() const;
    const std::string& title() const;
    const std::string& message() const;
    Timestamp issued_at() const;
    Timestamp expires_at() const;
    const std::string& source_rule_id() const;

private:
    std::string id_;
    AlertLevel level_;
    std::string region_;
    std::string title_;
    std::string message_;
    Timestamp issued_at_;
    Timestamp expires_at_;
    std::string source_rule_id_;
};
