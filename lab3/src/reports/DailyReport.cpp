#include "DailyReport.hpp"

#include <utility>

DailyReport::DailyReport(std::string title, GeoLocation location,
                         ForecastDay day)
    : Report(std::move(title), std::move(location), day.period()),
      day_(std::move(day)) {}

std::string DailyReport::summary() const {
    return day_.describe();
}

const ForecastDay& DailyReport::day() const {
    return day_;
}

double DailyReport::min_temperature() const {
    return day_.min_temperature();
}

double DailyReport::max_temperature() const {
    return day_.max_temperature();
}

bool DailyReport::precipitation_expected() const {
    return day_.precipitation_expected();
}
