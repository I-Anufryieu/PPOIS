#pragma once

#include "Constants.hpp"

#include <cstddef>
#include <string>
#include <vector>

class Forecast;

class ForecastComparison {
public:
    ForecastComparison(const Forecast& first, const Forecast& second);

    std::size_t shared_point_count() const;
    double average_difference() const;
    double mean_absolute_difference() const;
    double max_difference() const;
    double agreement_ratio(
        double tolerance_c = DEFAULT_FORECAST_TOLERANCE_C) const;
    std::string describe() const;

private:
    std::vector<double> differences_;
};
