#pragma once

#include "ForecastModel.hpp"
#include "ForecastProvider.hpp"

#include <string>

class SimulatedForecastProvider : public ForecastProvider {
public:
    SimulatedForecastProvider();
    explicit SimulatedForecastProvider(ForecastModel model);

    Forecast forecast_for(const WeatherQuery& query) const override;
    bool supports(const WeatherQuery& query) const override;
    std::string name() const override;

    const ForecastModel& model() const;

private:
    ForecastModel model_;
};
