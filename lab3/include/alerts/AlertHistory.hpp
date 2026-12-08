#pragma once

#include "Alert.hpp"
#include "AlertLevel.hpp"
#include "Types.hpp"

#include <cstddef>
#include <string>
#include <vector>

class AlertHistory {
public:
    bool add(const Alert& alert);
    bool remove(const std::string& id);
    const Alert* find(const std::string& id) const;

    std::vector<const Alert*> active_at(Timestamp now) const;
    std::vector<const Alert*> for_region(const std::string& region) const;
    std::size_t count_at_least(const AlertLevel& level) const;
    std::size_t purge_expired(Timestamp now);
    std::size_t critical_count() const;
    std::string summary() const;

    std::size_t size() const;
    bool empty() const;
    const std::vector<Alert>& alerts() const;
    void set_max_entries(std::size_t limit);
    std::size_t max_entries() const;

private:
    std::vector<Alert> alerts_;
    std::size_t max_entries_ = 0;
};
