#pragma once

#include "Enums.hpp"

#include <string>

class AlertChannel {
public:
    AlertChannel(ChannelType type, std::string destination,
                 bool enabled = true, int priority = 1, int retry_limit = 3);

    bool is_enabled() const;
    void enable();
    void disable();
    std::string describe() const;

    ChannelType type() const;
    const std::string& destination() const;
    int priority() const;
    int retry_limit() const;

private:
    ChannelType type_;
    std::string destination_;
    bool enabled_;
    int priority_;
    int retry_limit_;
};
