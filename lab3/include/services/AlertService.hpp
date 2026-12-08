#pragma once

#include "Alert.hpp"
#include "AlertEngine.hpp"
#include "AlertHistory.hpp"
#include "AlertRule.hpp"
#include "Constants.hpp"
#include "SensorReading.hpp"
#include "Types.hpp"

#include <cstddef>
#include <string>
#include <vector>

class AlertService {
public:
    AlertService() = default;

    bool add_rule(const AlertRule& rule);
    bool remove_rule(const std::string& rule_id);
    const AlertRule* find_rule(const std::string& rule_id) const;

    std::vector<Alert> evaluate(
        const SensorReading& reading, const std::string& region,
        Timestamp issued_at,
        int duration_minutes = DEFAULT_ALERT_DURATION_MINUTES);

    std::vector<const Alert*> active_alerts(Timestamp now) const;
    std::size_t purge_expired(Timestamp now);

    std::size_t rule_count() const;
    std::size_t history_size() const;
    const AlertHistory& history() const;
    const AlertEngine& engine() const;

private:
    AlertEngine engine_;
};
