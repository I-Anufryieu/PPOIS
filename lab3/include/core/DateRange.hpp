#pragma once

#include "Types.hpp"

#include <vector>

class DateRange {
public:
    DateRange(Timestamp start, Timestamp end);

    bool contains(Timestamp moment) const;
    double duration_hours() const;
    bool overlaps(const DateRange& other) const;
    std::vector<DateRange> split_by_day() const;

    Timestamp start() const;
    Timestamp end() const;

private:
    Timestamp start_;
    Timestamp end_;
};
