#pragma once

#include "DateRange.hpp"
#include "ForecastDay.hpp"
#include "GeoLocation.hpp"
#include "Types.hpp"

#include <cstddef>
#include <string>
#include <vector>

class Forecast {
public:
    Forecast(GeoLocation location, std::string model_name, Timestamp issued_at);

    bool add_day(const ForecastDay& day);
    const ForecastDay& day_at(Timestamp moment) const;
    double temperature_at(Timestamp moment) const;
    bool covers(const DateRange& range) const;
    double average_temperature() const;
    std::string describe() const;

    const GeoLocation& location() const;
    const std::string& model_name() const;
    Timestamp issued_at() const;
    const std::vector<ForecastDay>& days() const;
    std::size_t day_count() const;

private:
    GeoLocation location_;
    std::string model_name_;
    Timestamp issued_at_;
    std::vector<ForecastDay> days_;
};
