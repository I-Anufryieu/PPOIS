#include "Subscriber.hpp"

#include <utility>

Subscriber::Subscriber(User user, std::string region, AlertLevel minimum_level,
                       std::string language,
                       std::size_t max_notifications_per_day)
    : user_(std::move(user)), region_(std::move(region)),
      minimum_level_(std::move(minimum_level)), language_(std::move(language)),
      max_notifications_per_day_(max_notifications_per_day) {}

bool Subscriber::add_channel(const AlertChannel& channel) {
    if (has_channel(channel.type())) {
        return false;
    }
    channels_.push_back(channel);
    return true;
}

bool Subscriber::remove_channel(ChannelType type) {
    for (auto it = channels_.begin(); it != channels_.end(); ++it) {
        if (it->type() == type) {
            channels_.erase(it);
            return true;
        }
    }
    return false;
}

bool Subscriber::enable_channel(ChannelType type) {
    for (auto& channel : channels_) {
        if (channel.type() == type) {
            channel.enable();
            return true;
        }
    }
    return false;
}

bool Subscriber::disable_channel(ChannelType type) {
    for (auto& channel : channels_) {
        if (channel.type() == type) {
            channel.disable();
            return true;
        }
    }
    return false;
}

bool Subscriber::has_channel(ChannelType type) const {
    for (const auto& channel : channels_) {
        if (channel.type() == type) {
            return true;
        }
    }
    return false;
}

bool Subscriber::wants(const AlertLevel& level) const {
    return level.is_at_least(minimum_level_);
}

bool Subscriber::can_receive(const AlertLevel& level) const {
    return wants(level) && enabled_channel_count() > 0;
}

bool Subscriber::matches_region(const std::string& region) const {
    return region_.empty() || region_ == region;
}

std::size_t Subscriber::channel_count() const {
    return channels_.size();
}

std::size_t Subscriber::enabled_channel_count() const {
    std::size_t count = 0;
    for (const auto& channel : channels_) {
        if (channel.is_enabled()) {
            ++count;
        }
    }
    return count;
}

std::string Subscriber::describe() const {
    const std::size_t count = channel_count();
    std::string text = user_.name() + " [" + user_.id() + "]: " +
                       to_string(minimum_level_.severity()) + "+, " +
                       std::to_string(count) +
                       (count == 1 ? " channel" : " channels");
    if (language_ != "ru") {
        text += ", " + language_;
    }
    return text;
}

const User& Subscriber::user() const {
    return user_;
}

const std::string& Subscriber::region() const {
    return region_;
}

const AlertLevel& Subscriber::minimum_level() const {
    return minimum_level_;
}

const std::vector<AlertChannel>& Subscriber::channels() const {
    return channels_;
}

const std::string& Subscriber::language() const {
    return language_;
}

std::size_t Subscriber::max_notifications_per_day() const {
    return max_notifications_per_day_;
}
