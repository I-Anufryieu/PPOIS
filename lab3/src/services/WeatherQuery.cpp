#include "WeatherQuery.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <cmath>
#include <utility>

WeatherQuery::WeatherQuery(GeoLocation location, DateRange period,
                           std::string region)
    : location_(std::move(location)), period_(period),
      region_(std::move(region)) {
    const double hours = period_.duration_hours();
    if (hours <= 0.0) {
        throw InvalidForecastException("Период запроса должен быть непустым");
    }
    if (hours > static_cast<double>(MAX_FORECAST_DAYS * HOURS_PER_DAY)) {
        throw InvalidForecastException(
            "Период запроса превышает горизонт прогноза");
    }
    if (region_.empty()) {
        region_ = location_.region();
    }
}

std::size_t WeatherQuery::day_count() const {
    return static_cast<std::size_t>(
        std::ceil(period_.duration_hours() /
                  static_cast<double>(HOURS_PER_DAY)));
}

std::string WeatherQuery::describe() const {
    return location_.name() + ", " + std::to_string(day_count()) + " days";
}

const GeoLocation& WeatherQuery::location() const {
    return location_;
}

const DateRange& WeatherQuery::period() const {
    return period_;
}

const std::string& WeatherQuery::region() const {
    return region_;
}
