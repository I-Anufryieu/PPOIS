#include "WeatherFacade.hpp"

#include "Constants.hpp"

#include <chrono>
#include <utility>

WeatherFacade::WeatherFacade() = default;

WeatherFacade::WeatherFacade(
    std::shared_ptr<const ForecastProvider> provider)
    : forecasts_(std::move(provider)) {}

StationService& WeatherFacade::stations() {
    return stations_;
}

const StationService& WeatherFacade::stations() const {
    return stations_;
}

ForecastService& WeatherFacade::forecasts() {
    return forecasts_;
}

const ForecastService& WeatherFacade::forecasts() const {
    return forecasts_;
}

AlertService& WeatherFacade::alerts() {
    return alerts_;
}

const AlertService& WeatherFacade::alerts() const {
    return alerts_;
}

SubscriptionService& WeatherFacade::subscriptions() {
    return subscriptions_;
}

const SubscriptionService& WeatherFacade::subscriptions() const {
    return subscriptions_;
}

WeatherQuery WeatherFacade::query(const GeoLocation& location,
                                  const DateRange& period,
                                  const std::string& region) const {
    return WeatherQuery(location, period, region);
}

Forecast WeatherFacade::forecast_for(const GeoLocation& location,
                                     const DateRange& period) const {
    return forecasts_.forecast_for(query(location, period));
}

DailyReport WeatherFacade::daily_report(const GeoLocation& location,
                                        Timestamp day_start,
                                        const std::string& title) const {
    const DateRange day(
        day_start, day_start + std::chrono::hours(HOURS_PER_DAY));
    return forecasts_.daily_report(query(location, day), day_start, title);
}

WeeklyReport WeatherFacade::weekly_report(const GeoLocation& location,
                                          const DateRange& week,
                                          const std::string& title) const {
    return forecasts_.weekly_report(query(location, week), week, title);
}

std::vector<Alert> WeatherFacade::evaluate(const SensorReading& reading,
                                           const std::string& region,
                                           Timestamp now) {
    return alerts_.evaluate(reading, region, now);
}

std::size_t WeatherFacade::publish(const SensorReading& reading,
                                   const std::string& region, Timestamp now) {
    const std::vector<Alert> generated = evaluate(reading, region, now);
    if (generated.empty()) {
        return 0;
    }
    return subscriptions_.broadcast(generated, now);
}
