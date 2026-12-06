#include "AlertService.hpp"

bool AlertService::add_rule(const AlertRule& rule) {
    return engine_.add_rule(rule);
}

bool AlertService::remove_rule(const std::string& rule_id) {
    return engine_.remove_rule(rule_id);
}

const AlertRule* AlertService::find_rule(const std::string& rule_id) const {
    return engine_.find_rule(rule_id);
}

std::vector<Alert> AlertService::evaluate(const SensorReading& reading,
                                          const std::string& region,
                                          Timestamp issued_at,
                                          int duration_minutes) {
    return engine_.evaluate(reading, region, issued_at, duration_minutes);
}

std::vector<const Alert*> AlertService::active_alerts(Timestamp now) const {
    return engine_.history().active_at(now);
}

std::size_t AlertService::purge_expired(Timestamp now) {
    return engine_.history().purge_expired(now);
}

std::size_t AlertService::rule_count() const {
    return engine_.rule_count();
}

std::size_t AlertService::history_size() const {
    return engine_.history().size();
}

const AlertHistory& AlertService::history() const {
    return engine_.history();
}

const AlertEngine& AlertService::engine() const {
    return engine_;
}
