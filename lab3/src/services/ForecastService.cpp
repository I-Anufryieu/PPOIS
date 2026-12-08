#include "ForecastService.hpp"

#include "ReportBuilder.hpp"
#include "SimulatedForecastProvider.hpp"
#include "WeatherExceptions.hpp"

#include <memory>
#include <utility>

ForecastService::ForecastService()
    : ForecastService(std::make_shared<SimulatedForecastProvider>()) {}

ForecastService::ForecastService(
    std::shared_ptr<const ForecastProvider> provider)
    : provider_(std::move(provider)) {
    if (!provider_) {
        throw InvalidForecastException("Провайдер прогноза не задан");
    }
}

Forecast ForecastService::forecast_for(const WeatherQuery& query) const {
    return provider_->forecast_for(query);
}

bool ForecastService::supports(const WeatherQuery& query) const {
    return provider_->supports(query);
}

std::string ForecastService::provider_name() const {
    return provider_->name();
}

DailyReport ForecastService::daily_report(const WeatherQuery& query,
                                          Timestamp day_start,
                                          const std::string& title) const {
    return ReportBuilder::build_daily(forecast_for(query), day_start, title);
}

WeeklyReport ForecastService::weekly_report(const WeatherQuery& query,
                                            const DateRange& period,
                                            const std::string& title) const {
    return ReportBuilder::build_weekly(forecast_for(query), period, title);
}

const std::shared_ptr<const ForecastProvider>& ForecastService::provider() const {
    return provider_;
}
