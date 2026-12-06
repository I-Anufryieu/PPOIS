#pragma once

#include "Alert.hpp"
#include "AlertService.hpp"
#include "DailyReport.hpp"
#include "DateRange.hpp"
#include "Forecast.hpp"
#include "ForecastProvider.hpp"
#include "ForecastService.hpp"
#include "GeoLocation.hpp"
#include "SensorReading.hpp"
#include "StationService.hpp"
#include "SubscriptionService.hpp"
#include "Types.hpp"
#include "WeatherQuery.hpp"
#include "WeeklyReport.hpp"

#include <memory>
#include <string>
#include <vector>

class WeatherFacade {
public:
    WeatherFacade();
    explicit WeatherFacade(std::shared_ptr<const ForecastProvider> provider);

    StationService& stations();
    const StationService& stations() const;
    ForecastService& forecasts();
    const ForecastService& forecasts() const;
    AlertService& alerts();
    const AlertService& alerts() const;
    SubscriptionService& subscriptions();
    const SubscriptionService& subscriptions() const;

    WeatherQuery query(const GeoLocation& location, const DateRange& period,
                       const std::string& region = "") const;

    Forecast forecast_for(const GeoLocation& location,
                          const DateRange& period) const;
    DailyReport daily_report(const GeoLocation& location, Timestamp day_start,
                             const std::string& title) const;
    WeeklyReport weekly_report(const GeoLocation& location,
                               const DateRange& week,
                               const std::string& title) const;

    std::vector<Alert> evaluate(const SensorReading& reading,
                                const std::string& region, Timestamp now);
    std::size_t publish(const SensorReading& reading,
                        const std::string& region, Timestamp now);

private:
    StationService stations_;
    ForecastService forecasts_;
    AlertService alerts_;
    SubscriptionService subscriptions_;
};
