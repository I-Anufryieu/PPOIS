#pragma once

#include "AlertLevel.hpp"
#include "Enums.hpp"
#include "SensorReading.hpp"

#include <string>

class AlertRule {
public:
    AlertRule(std::string id, std::string name, AlertLevel level,
              SensorType metric, ComparisonOperator comparison, double threshold,
              std::string region = "");

    bool applies_to_region(const std::string& region) const;
    bool triggers(const SensorReading& reading) const;
    bool matches(const SensorReading& reading, const std::string& region) const;
    bool is_enabled() const;
    void enable();
    void disable();
    std::string describe() const;

    const std::string& id() const;
    const std::string& name() const;
    const AlertLevel& level() const;
    const std::string& region() const;
    SensorType metric() const;
    ComparisonOperator comparison() const;
    double threshold() const;

private:
    std::string id_;
    std::string name_;
    AlertLevel level_;
    std::string region_;
    SensorType metric_;
    ComparisonOperator comparison_;
    double threshold_;
    bool enabled_;
};
