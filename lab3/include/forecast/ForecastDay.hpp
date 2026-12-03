#pragma once

#include "DateRange.hpp"
#include "ForecastPoint.hpp"
#include "Types.hpp"

#include <cstddef>
#include <string>
#include <vector>

class ForecastDay {
public:
    explicit ForecastDay(DateRange period);

    bool add_point(const ForecastPoint& point);
    bool contains(Timestamp moment) const;
    const ForecastPoint& point_at(Timestamp moment) const;
    double min_temperature() const;
    double max_temperature() const;
    double average_temperature() const;
    bool precipitation_expected() const;
    std::string describe() const;

    const DateRange& period() const;
    const std::vector<ForecastPoint>& points() const;
    std::size_t point_count() const;

private:
    DateRange period_;
    std::vector<ForecastPoint> points_;
};
