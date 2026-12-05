#pragma once

#include "ForecastDay.hpp"
#include "Report.hpp"

#include <cstddef>
#include <string>
#include <vector>

class WeeklyReport : public Report {
public:
    WeeklyReport(std::string title, GeoLocation location, DateRange period);

    bool add_day(const ForecastDay& day);
    std::size_t day_count() const;
    std::size_t point_count() const;
    double min_temperature() const;
    double max_temperature() const;
    double average_temperature() const;
    std::size_t precipitation_days() const;
    std::string summary() const override;

    const std::vector<ForecastDay>& days() const;

private:
    std::vector<ForecastDay> days_;
};
