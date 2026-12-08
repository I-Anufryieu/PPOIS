#pragma once

#include "Enums.hpp"

#include <cstddef>
#include <string>

class Forecast;

class ForecastTrend {
public:
    explicit ForecastTrend(const Forecast& forecast);

    TrendDirection direction() const;
    double delta_c() const;
    double rate_per_day() const;
    bool is_significant() const;
    std::size_t sample_count() const;
    std::string describe() const;

private:
    TrendDirection direction_;
    double delta_c_;
    double rate_per_day_;
    std::size_t sample_count_;
};
