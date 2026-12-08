#pragma once

#include "ClimateReport.hpp"
#include "DailyReport.hpp"
#include "DateRange.hpp"
#include "Forecast.hpp"
#include "GeoLocation.hpp"
#include "Types.hpp"
#include "WeeklyReport.hpp"

#include <string>
#include <vector>

class ReportBuilder {
public:
    static DailyReport build_daily(const Forecast& forecast, Timestamp day_start,
                                   const std::string& title);

    static WeeklyReport build_weekly(const Forecast& forecast,
                                     const DateRange& period,
                                     const std::string& title);

    static ClimateReport build_climate(const GeoLocation& location,
                                       const DateRange& period,
                                       const std::vector<double>& temperatures,
                                       const std::vector<double>& precipitation_mm,
                                       const std::string& title);
};
