#pragma once

#include "ConfidenceInterval.hpp"
#include "Constants.hpp"
#include "Precipitation.hpp"
#include "Temperature.hpp"
#include "Types.hpp"
#include "Wind.hpp"

#include <string>

class ForecastPoint {
public:
    ForecastPoint(Timestamp valid_at, Temperature temperature, Wind wind,
                  Precipitation precipitation,
                  const ConfidenceInterval& temperature_interval);

    bool is_valid_at(Timestamp moment) const;
    double feels_like() const;
    bool precipitation_expected() const;
    bool agrees_with(const Temperature& actual,
                     double tolerance_c = DEFAULT_FORECAST_TOLERANCE_C) const;
    std::string describe() const;

    Timestamp valid_at() const;
    const Temperature& temperature() const;
    const Wind& wind() const;
    const Precipitation& precipitation() const;
    const ConfidenceInterval& temperature_interval() const;

private:
    Timestamp valid_at_;
    Temperature temperature_;
    Wind wind_;
    Precipitation precipitation_;
    ConfidenceInterval temperature_interval_;
};
