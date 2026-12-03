#pragma once

#include "Constants.hpp"
#include "SensorReading.hpp"

#include <cstddef>
#include <string>
#include <vector>

class Forecast;

class ForecastAccuracy {
public:
    ForecastAccuracy(const Forecast& forecast,
                     const std::vector<SensorReading>& observations);

    std::size_t sample_count() const;
    double mean_absolute_error() const;
    double bias() const;
    double within_tolerance_ratio(
        double tolerance_c = DEFAULT_FORECAST_TOLERANCE_C) const;
    double score() const;
    std::string grade() const;
    std::string describe() const;

private:
    std::vector<double> errors_;
    std::vector<double> magnitudes_;
};
