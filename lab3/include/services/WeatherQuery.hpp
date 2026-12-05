#pragma once

#include "DateRange.hpp"
#include "GeoLocation.hpp"

#include <cstddef>
#include <string>

class WeatherQuery {
public:
    WeatherQuery(GeoLocation location, DateRange period,
                 std::string region = "");

    std::size_t day_count() const;
    std::string describe() const;

    const GeoLocation& location() const;
    const DateRange& period() const;
    const std::string& region() const;

private:
    GeoLocation location_;
    DateRange period_;
    std::string region_;
};
