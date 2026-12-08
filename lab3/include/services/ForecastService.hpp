#pragma once

#include "DailyReport.hpp"
#include "DateRange.hpp"
#include "Forecast.hpp"
#include "ForecastProvider.hpp"
#include "Types.hpp"
#include "WeatherQuery.hpp"
#include "WeeklyReport.hpp"

#include <memory>
#include <string>

class ForecastService {
public:
    ForecastService();
    explicit ForecastService(std::shared_ptr<const ForecastProvider> provider);

    Forecast forecast_for(const WeatherQuery& query) const;
    bool supports(const WeatherQuery& query) const;
    std::string provider_name() const;

    DailyReport daily_report(const WeatherQuery& query, Timestamp day_start,
                             const std::string& title) const;
    WeeklyReport weekly_report(const WeatherQuery& query,
                               const DateRange& period,
                               const std::string& title) const;

    const std::shared_ptr<const ForecastProvider>& provider() const;

private:
    std::shared_ptr<const ForecastProvider> provider_;
};
