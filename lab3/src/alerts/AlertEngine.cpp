#include "AlertEngine.hpp"

#include "WeatherExceptions.hpp"

#include <chrono>
#include <iomanip>
#include <sstream>
#include <utility>

namespace {

std::string build_message(const AlertRule& rule, const SensorReading& reading) {
    std::ostringstream stream;
    stream << to_string(rule.metric()) << " " << std::fixed << std::setprecision(1)
           << reading.value() << " " << to_string(rule.comparison()) << " "
           << rule.threshold();
    return stream.str();
}

}

bool AlertEngine::add_rule(const AlertRule& rule) {
    if (find_rule(rule.id()) != nullptr) {
        return false;
    }
    rules_.push_back(rule);
    return true;
}

bool AlertEngine::remove_rule(const std::string& id) {
    for (auto it = rules_.begin(); it != rules_.end(); ++it) {
        if (it->id() == id) {
            rules_.erase(it);
            return true;
        }
    }
    return false;
}

const AlertRule* AlertEngine::find_rule(const std::string& id) const {
    for (const auto& rule : rules_) {
        if (rule.id() == id) {
            return &rule;
        }
    }
    return nullptr;
}

std::vector<Alert> AlertEngine::evaluate(const SensorReading& reading,
                                         const std::string& region,
                                         Timestamp issued_at,
                                         int duration_minutes) {
    if (duration_minutes < MIN_ALERT_DURATION_MINUTES) {
        throw InvalidAlertException("Длительность тревоги должна быть положительной");
    }

    std::vector<Alert> generated;
    for (const auto& rule : rules_) {
        if (!rule.matches(reading, region)) {
            continue;
        }
        const std::string alert_id =
            rule.id() + "-" + std::to_string(next_alert_id_++);
        const int minutes = duration_minutes == DEFAULT_ALERT_DURATION_MINUTES
                                ? rule.duration_minutes()
                                : duration_minutes;
        const Alert alert(
            alert_id, rule.level(), region, rule.name(),
            build_message(rule, reading), issued_at,
            issued_at + std::chrono::minutes(minutes), rule.id());
        history_.add(alert);
        generated.push_back(alert);
    }
    return generated;
}

std::size_t AlertEngine::rule_count() const {
    return rules_.size();
}

const std::vector<AlertRule>& AlertEngine::rules() const {
    return rules_;
}

const AlertHistory& AlertEngine::history() const {
    return history_;
}

AlertHistory& AlertEngine::history() {
    return history_;
}
