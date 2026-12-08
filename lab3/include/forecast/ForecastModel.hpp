#pragma once

#include "Constants.hpp"
#include "DateRange.hpp"

#include <string>

class ForecastModel {
public:
    ForecastModel(std::string name, std::string version, double resolution_km,
                  int max_horizon_days,
                  double expected_error_c = DEFAULT_FORECAST_TOLERANCE_C,
                  std::string provider = "");

    bool covers(const DateRange& range) const;
    std::string full_name() const;
    std::string describe() const;

    const std::string& name() const;
    const std::string& version() const;
    double resolution_km() const;
    int max_horizon_days() const;
    double expected_error_c() const;
    const std::string& provider() const;

private:
    std::string name_;
    std::string version_;
    double resolution_km_;
    int max_horizon_days_;
    double expected_error_c_;
    std::string provider_;
};
