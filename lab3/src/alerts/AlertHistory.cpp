#include "AlertHistory.hpp"

#include <algorithm>

bool AlertHistory::add(const Alert& alert) {
    if (find(alert.id()) != nullptr) {
        return false;
    }
    alerts_.push_back(alert);
    if (max_entries_ > 0 && alerts_.size() > max_entries_) {
        alerts_.erase(alerts_.begin());
    }
    return true;
}

bool AlertHistory::remove(const std::string& id) {
    for (auto it = alerts_.begin(); it != alerts_.end(); ++it) {
        if (it->id() == id) {
            alerts_.erase(it);
            return true;
        }
    }
    return false;
}

const Alert* AlertHistory::find(const std::string& id) const {
    for (const auto& alert : alerts_) {
        if (alert.id() == id) {
            return &alert;
        }
    }
    return nullptr;
}

std::vector<const Alert*> AlertHistory::active_at(Timestamp now) const {
    std::vector<const Alert*> result;
    for (const auto& alert : alerts_) {
        if (alert.is_active(now)) {
            result.push_back(&alert);
        }
    }
    return result;
}

std::vector<const Alert*> AlertHistory::for_region(
    const std::string& region) const {
    std::vector<const Alert*> result;
    for (const auto& alert : alerts_) {
        if (alert.region().empty() || alert.region() == region) {
            result.push_back(&alert);
        }
    }
    return result;
}

std::size_t AlertHistory::count_at_least(const AlertLevel& level) const {
    std::size_t count = 0;
    for (const auto& alert : alerts_) {
        if (alert.level().is_at_least(level)) {
            ++count;
        }
    }
    return count;
}

std::size_t AlertHistory::purge_expired(Timestamp now) {
    const std::size_t before = alerts_.size();
    alerts_.erase(std::remove_if(alerts_.begin(), alerts_.end(),
                                 [now](const Alert& alert) {
                                     return alert.is_expired(now);
                                 }),
                  alerts_.end());
    return before - alerts_.size();
}

std::size_t AlertHistory::critical_count() const {
    std::size_t count = 0;
    for (const auto& alert : alerts_) {
        if (alert.is_critical()) {
            ++count;
        }
    }
    return count;
}

std::string AlertHistory::summary() const {
    return std::to_string(size()) + " alerts, " +
           std::to_string(critical_count()) + " critical";
}

std::size_t AlertHistory::size() const {
    return alerts_.size();
}

bool AlertHistory::empty() const {
    return alerts_.empty();
}

const std::vector<Alert>& AlertHistory::alerts() const {
    return alerts_;
}

void AlertHistory::set_max_entries(std::size_t limit) {
    max_entries_ = limit;
    while (max_entries_ > 0 && alerts_.size() > max_entries_) {
        alerts_.erase(alerts_.begin());
    }
}

std::size_t AlertHistory::max_entries() const {
    return max_entries_;
}
