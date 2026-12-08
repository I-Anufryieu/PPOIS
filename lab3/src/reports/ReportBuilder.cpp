#include "ReportBuilder.hpp"

#include "Constants.hpp"
#include "ReportStatistics.hpp"
#include "WeatherExceptions.hpp"

#include <cmath>

DailyReport ReportBuilder::build_daily(const Forecast& forecast,
                                       Timestamp day_start,
                                       const std::string& title) {
    return DailyReport(title, forecast.location(), forecast.day_at(day_start));
}

WeeklyReport ReportBuilder::build_weekly(const Forecast& forecast,
                                         const DateRange& period,
                                         const std::string& title) {
    WeeklyReport report(title, forecast.location(), period);
    for (const auto& day : forecast.days()) {
        if (day.period().start() < period.start() ||
            day.period().start() >= period.end()) {
            continue;
        }
        report.add_day(day);
    }
    if (report.day_count() == 0) {
        throw InvalidReportException("В периоде нет дней прогноза для отчёта");
    }
    return report;
}

ClimateReport ReportBuilder::build_climate(
    const GeoLocation& location, const DateRange& period,
    const std::vector<double>& temperatures,
    const std::vector<double>& precipitation_mm, const std::string& title) {
    const ReportStatistics statistics(temperatures);
    double precipitation_total = 0.0;
    for (const double value : precipitation_mm) {
        if (!std::isfinite(value) || value < MIN_PRECIPITATION_MM) {
            throw InvalidReportException(
                "Количество осадков задано некорректно");
        }
        precipitation_total += value;
    }
    return ClimateReport(title, location, period, statistics.average(),
                         precipitation_total);
}
