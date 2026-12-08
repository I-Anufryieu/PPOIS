#include "SimulatedForecastProvider.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <chrono>
#include <cmath>
#include <utility>

namespace {

double seasonal_temperature(const WeatherQuery& query, std::size_t day_index) {
    const double latitude_radians =
        query.location().coordinates().latitude() * PI / 180.0;
    return SIMULATED_BASE_TEMPERATURE_C +
           SIMULATED_SEASONAL_AMPLITUDE_C *
               std::sin(latitude_radians +
                        static_cast<double>(day_index) * SIMULATED_SEASONAL_STEP);
}

double daily_offset(int hour) {
    return SIMULATED_DAILY_AMPLITUDE_C *
           std::sin(2.0 * PI * (static_cast<double>(hour) - 9.0) /
                    HOURS_PER_DAY);
}

}

SimulatedForecastProvider::SimulatedForecastProvider()
    : SimulatedForecastProvider(ForecastModel(
          "simulated", "1.0", 2.5, MAX_FORECAST_DAYS,
          DEFAULT_FORECAST_TOLERANCE_C)) {}

SimulatedForecastProvider::SimulatedForecastProvider(ForecastModel model)
    : model_(std::move(model)) {}

Forecast SimulatedForecastProvider::forecast_for(
    const WeatherQuery& query) const {
    if (!supports(query)) {
        throw InvalidForecastException("Провайдер не поддерживает запрос");
    }

    Forecast forecast(query.location(), model_.full_name(),
                      query.period().start());
    const std::vector<DateRange> days = query.period().split_by_day();
    const int latitude_seed = std::abs(
        static_cast<int>(std::lround(query.location().coordinates().latitude())));

    for (std::size_t day_index = 0; day_index < days.size(); ++day_index) {
        ForecastDay day(days[day_index]);
        const int day_number = static_cast<int>(day_index);
        const double seasonal = seasonal_temperature(query, day_index);
        const bool wet = (day_number + latitude_seed) % SIMULATED_WET_DAY_PERIOD ==
                         1;

        for (int point_index = 0; point_index < SIMULATED_POINTS_PER_DAY;
             ++point_index) {
            const int hour = point_index * SIMULATED_POINT_INTERVAL_HOURS;
            const Timestamp moment =
                day.period().start() + std::chrono::hours(hour);
            if (moment > day.period().end()) {
                break;
            }

            const double celsius = seasonal + daily_offset(hour);
            const double wind_speed =
                SIMULATED_WIND_BASE_MPS + static_cast<double>(day_number % 4);
            const double wind_direction = std::fmod(
                static_cast<double>(day_number) *
                    SIMULATED_WIND_DIRECTION_STEP_DEGREES,
                DEGREES_IN_CIRCLE);
            const PrecipitationType precipitation_type =
                wet ? PrecipitationType::Rain : PrecipitationType::None;

            day.add_point(ForecastPoint(
                moment, Temperature(celsius), Wind(wind_speed, wind_direction),
                Precipitation(wet ? SIMULATED_PRECIPITATION_MM : 0.0,
                              precipitation_type),
                ConfidenceInterval(celsius - model_.expected_error_c(),
                                   celsius + model_.expected_error_c(),
                                   DEFAULT_CONFIDENCE_LEVEL)));
        }

        forecast.add_day(day);
    }

    return forecast;
}

bool SimulatedForecastProvider::supports(const WeatherQuery& query) const {
    return model_.covers(query.period());
}

std::string SimulatedForecastProvider::name() const {
    return model_.full_name();
}

const ForecastModel& SimulatedForecastProvider::model() const {
    return model_;
}
