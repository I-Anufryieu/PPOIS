#pragma once

#include "Types.hpp"

#include <string>

class TimeZone {
public:
    TimeZone(std::string name, int utc_offset_minutes);

    Timestamp local_time(Timestamp utc) const;
    std::string format_offset() const;
    bool is_same(const TimeZone& other) const;

    const std::string& name() const;
    int utc_offset_minutes() const;

private:
    std::string name_;
    int utc_offset_minutes_;
};
