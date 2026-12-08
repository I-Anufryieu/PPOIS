#pragma once

#include "AlertChannel.hpp"
#include "AlertLevel.hpp"
#include "User.hpp"

#include <cstddef>
#include <string>
#include <vector>

class Subscriber {
public:
    Subscriber(User user, std::string region, AlertLevel minimum_level,
               std::string language = "ru",
               std::size_t max_notifications_per_day = 0);

    bool add_channel(const AlertChannel& channel);
    bool remove_channel(ChannelType type);
    bool enable_channel(ChannelType type);
    bool disable_channel(ChannelType type);
    bool has_channel(ChannelType type) const;
    bool wants(const AlertLevel& level) const;
    bool can_receive(const AlertLevel& level) const;
    bool matches_region(const std::string& region) const;
    std::size_t channel_count() const;
    std::size_t enabled_channel_count() const;
    std::string describe() const;

    const User& user() const;
    const std::string& region() const;
    const AlertLevel& minimum_level() const;
    const std::vector<AlertChannel>& channels() const;
    const std::string& language() const;
    std::size_t max_notifications_per_day() const;

private:
    User user_;
    std::string region_;
    AlertLevel minimum_level_;
    std::vector<AlertChannel> channels_;
    std::string language_;
    std::size_t max_notifications_per_day_;
};
