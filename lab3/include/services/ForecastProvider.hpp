#pragma once

#include "Forecast.hpp"
#include "WeatherQuery.hpp"

#include <string>

class ForecastProvider {
public:
    virtual ~ForecastProvider() = default;

    virtual Forecast forecast_for(const WeatherQuery& query) const = 0;
    virtual bool supports(const WeatherQuery& query) const = 0;
    virtual std::string name() const = 0;
};
