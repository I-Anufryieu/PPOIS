#pragma once

#include "ForecastDay.hpp"
#include "Report.hpp"

#include <string>

class DailyReport : public Report {
public:
    DailyReport(std::string title, GeoLocation location, ForecastDay day);

    std::string summary() const override;

    const ForecastDay& day() const;
    double min_temperature() const;
    double max_temperature() const;
    bool precipitation_expected() const;

private:
    ForecastDay day_;
};
