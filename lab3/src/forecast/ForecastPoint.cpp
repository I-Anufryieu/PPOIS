#include "ForecastPoint.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <chrono>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <utility>

ForecastPoint::ForecastPoint(Timestamp valid_at, Temperature temperature, Wind wind,
                             Precipitation precipitation,
                             const ConfidenceInterval& temperature_interval)
    : valid_at_(valid_at), temperature_(temperature), wind_(wind),
      precipitation_(precipitation), temperature_interval_(temperature_interval) {
    if (!temperature_interval_.contains(temperature_.celsius())) {
        throw InvalidForecastException("Температура выходит за доверительный интервал");
    }
}

bool ForecastPoint::is_valid_at(Timestamp moment) const {
    const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(
        moment - valid_at_).count();
    const double minutes = std::abs(static_cast<double>(seconds)) / SECONDS_PER_MINUTE;
    return minutes <= FORECAST_POINT_WINDOW_MINUTES;
}

double ForecastPoint::feels_like() const {
    return temperature_.feels_like(wind_);
}

bool ForecastPoint::precipitation_expected() const {
    return precipitation_.amount_mm() > MIN_PRECIPITATION_MM;
}

bool ForecastPoint::agrees_with(const Temperature& actual, double tolerance_c) const {
    if (!std::isfinite(tolerance_c) || tolerance_c < 0.0) {
        throw InvalidForecastException("Допуск прогноза не может быть отрицательным");
    }
    return std::abs(temperature_.celsius() - actual.celsius()) <= tolerance_c;
}

std::string ForecastPoint::describe() const {
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(1) << temperature_.celsius() << " C, wind "
           << wind_.speed_mps() << " m/s, " << to_string(precipitation_.type()) << ", "
           << temperature_interval_.describe();
    return stream.str();
}

Timestamp ForecastPoint::valid_at() const {
    return valid_at_;
}

const Temperature& ForecastPoint::temperature() const {
    return temperature_;
}

const Wind& ForecastPoint::wind() const {
    return wind_;
}

const Precipitation& ForecastPoint::precipitation() const {
    return precipitation_;
}

const ConfidenceInterval& ForecastPoint::temperature_interval() const {
    return temperature_interval_;
}
