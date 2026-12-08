#include "TimeZone.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <chrono>
#include <cstdlib>
#include <iomanip>
#include <sstream>
#include <utility>

TimeZone::TimeZone(std::string name, int utc_offset_minutes)
    : name_(std::move(name)), utc_offset_minutes_(utc_offset_minutes) {
    if (name_.empty()) {
        throw InvalidTimeZoneException("Название часового пояса не может быть пустым");
    }
    if (utc_offset_minutes_ < MIN_UTC_OFFSET_MINUTES ||
        utc_offset_minutes_ > MAX_UTC_OFFSET_MINUTES) {
        throw InvalidTimeZoneException("Смещение часового пояса вне допустимого диапазона");
    }
}

Timestamp TimeZone::local_time(Timestamp utc) const {
    return utc + std::chrono::minutes(utc_offset_minutes_);
}

std::string TimeZone::format_offset() const {
    const char sign = utc_offset_minutes_ >= 0 ? '+' : '-';
    const int absolute_offset = std::abs(utc_offset_minutes_);
    const int hours = absolute_offset / MINUTES_PER_HOUR;
    const int minutes = absolute_offset % MINUTES_PER_HOUR;

    std::ostringstream stream;
    stream << "UTC" << sign
           << std::setw(2) << std::setfill('0') << hours << ":"
           << std::setw(2) << std::setfill('0') << minutes;
    return stream.str();
}

bool TimeZone::is_same(const TimeZone& other) const {
    return name_ == other.name_ && utc_offset_minutes_ == other.utc_offset_minutes_;
}

const std::string& TimeZone::name() const {
    return name_;
}

int TimeZone::utc_offset_minutes() const {
    return utc_offset_minutes_;
}
