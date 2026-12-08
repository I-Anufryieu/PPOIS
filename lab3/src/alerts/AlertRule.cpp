#include "AlertRule.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <utility>

namespace {

bool compare(double value, ComparisonOperator comparison, double threshold) {
    switch (comparison) {
        case ComparisonOperator::GreaterThan:
            return value > threshold;
        case ComparisonOperator::GreaterOrEqual:
            return value >= threshold;
        case ComparisonOperator::LessThan:
            return value < threshold;
        case ComparisonOperator::LessOrEqual:
            return value <= threshold;
        case ComparisonOperator::Equal:
            return std::abs(value - threshold) <= ALERT_EQUALITY_TOLERANCE;
    }
    return false;
}

}

AlertRule::AlertRule(std::string id, std::string name, AlertLevel level,
                     SensorType metric, ComparisonOperator comparison,
                     double threshold, std::string region, int duration_minutes)
    : id_(std::move(id)), name_(std::move(name)), level_(std::move(level)),
      region_(std::move(region)), metric_(metric), comparison_(comparison),
      threshold_(threshold), enabled_(true), duration_minutes_(duration_minutes) {
    if (id_.empty()) {
        throw InvalidAlertException("Идентификатор правила тревоги не может быть пустым");
    }
    if (name_.empty()) {
        throw InvalidAlertException("Название правила тревоги не может быть пустым");
    }
    if (!std::isfinite(threshold_)) {
        throw InvalidAlertException("Порог правила тревоги должен быть числом");
    }
    if (duration_minutes_ < MIN_ALERT_DURATION_MINUTES) {
        throw InvalidAlertException("Длительность тревоги должна быть положительной");
    }
}

bool AlertRule::applies_to_region(const std::string& region) const {
    return region_.empty() || region_ == region;
}

bool AlertRule::triggers(const SensorReading& reading) const {
    if (!enabled_ || reading.type() != metric_ || !reading.is_usable()) {
        return false;
    }
    return compare(reading.value(), comparison_, threshold_);
}

bool AlertRule::matches(const SensorReading& reading,
                        const std::string& region) const {
    return applies_to_region(region) && triggers(reading);
}

bool AlertRule::is_enabled() const {
    return enabled_;
}

void AlertRule::enable() {
    enabled_ = true;
}

void AlertRule::disable() {
    enabled_ = false;
}

std::string AlertRule::describe() const {
    std::ostringstream stream;
    stream << id_ << " " << name_ << " ["
           << (region_.empty() ? "all" : region_) << "]: " << to_string(metric_)
           << " " << to_string(comparison_) << " " << std::fixed
           << std::setprecision(1) << threshold_ << " ("
           << to_string(level_.severity()) << ")";
    return stream.str();
}

const std::string& AlertRule::id() const {
    return id_;
}

const std::string& AlertRule::name() const {
    return name_;
}

const AlertLevel& AlertRule::level() const {
    return level_;
}

const std::string& AlertRule::region() const {
    return region_;
}

SensorType AlertRule::metric() const {
    return metric_;
}

ComparisonOperator AlertRule::comparison() const {
    return comparison_;
}

double AlertRule::threshold() const {
    return threshold_;
}

int AlertRule::duration_minutes() const {
    return duration_minutes_;
}
