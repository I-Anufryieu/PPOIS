#pragma once

#include "Report.hpp"
#include "Temperature.hpp"

#include <string>

class ClimateReport : public Report {
public:
    ClimateReport(std::string title, GeoLocation location, DateRange period,
                  double normal_temperature_c,
                  double normal_precipitation_mm);

    double normal_temperature_c() const;
    double normal_precipitation_mm() const;
    double temperature_deviation(const Temperature& observed) const;
    std::string classify(const Temperature& observed) const;
    std::string summary() const override;

private:
    double normal_temperature_c_;
    double normal_precipitation_mm_;
};
