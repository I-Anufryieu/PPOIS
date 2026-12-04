#pragma once

#include "Enums.hpp"

#include <string>

class AlertChannel {
public:
    AlertChannel(ChannelType type, std::string destination,
                 bool enabled = true);

    bool is_enabled() const;
    void enable();
    void disable();
    std::string describe() const;

    ChannelType type() const;
    const std::string& destination() const;

private:
    ChannelType type_;
    std::string destination_;
    bool enabled_;
};
