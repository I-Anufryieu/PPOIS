#include "DateRange.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <chrono>

DateRange::DateRange(Timestamp start, Timestamp end)
    : start_(start), end_(end) {
    if (end_ < start_) {
        throw InvalidDateRangeException("Конец периода не может быть раньше начала");
    }
}

bool DateRange::contains(Timestamp moment) const {
    return moment >= start_ && moment <= end_;
}

double DateRange::duration_hours() const {
    const auto minutes = std::chrono::duration_cast<std::chrono::minutes>(end_ - start_);
    return static_cast<double>(minutes.count()) / MINUTES_PER_HOUR;
}

bool DateRange::overlaps(const DateRange& other) const {
    return start_ <= other.end_ && other.start_ <= end_;
}

std::vector<DateRange> DateRange::split_by_day() const {
    std::vector<DateRange> result;
    Timestamp cursor = start_;

    while (cursor < end_) {
        Timestamp next = cursor + std::chrono::hours(HOURS_PER_DAY);
        if (next > end_) {
            next = end_;
        }
        result.emplace_back(cursor, next);
        cursor = next;
    }

    return result;
}

Timestamp DateRange::start() const {
    return start_;
}

Timestamp DateRange::end() const {
    return end_;
}
