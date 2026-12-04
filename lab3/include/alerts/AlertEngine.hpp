#pragma once

#include "Alert.hpp"
#include "AlertHistory.hpp"
#include "AlertRule.hpp"
#include "Constants.hpp"
#include "SensorReading.hpp"
#include "Types.hpp"

#include <cstddef>
#include <string>
#include <vector>

class AlertEngine {
public:
    bool add_rule(const AlertRule& rule);
    bool remove_rule(const std::string& id);
    const AlertRule* find_rule(const std::string& id) const;

    std::vector<Alert> evaluate(
        const SensorReading& reading, const std::string& region,
        Timestamp issued_at,
        int duration_minutes = DEFAULT_ALERT_DURATION_MINUTES);

    std::size_t rule_count() const;
    const std::vector<AlertRule>& rules() const;
    const AlertHistory& history() const;
    AlertHistory& history();

private:
    std::vector<AlertRule> rules_;
    AlertHistory history_;
    std::size_t next_alert_id_ = 1;
};
