#include "Humidity.hpp"

#include "Constants.hpp"
#include "Temperature.hpp"
#include "WeatherExceptions.hpp"

#include <cmath>

Humidity::Humidity(double percent)
    : percent_(percent) {
    if (!std::isfinite(percent_) || percent_ < MIN_HUMIDITY_PERCENT ||
        percent_ > MAX_HUMIDITY_PERCENT) {
        throw InvalidMeasurementException("Влажность должна быть в диапазоне от 0 до 100");
    }
}

double Humidity::dew_point(const Temperature& temperature) const {
    if (percent_ <= 0.0) {
        return ABSOLUTE_ZERO_C;
    }

    const double temperature_c = temperature.celsius();
    const double gamma = std::log(percent_ / PERCENT_SCALE) +
                         (MAGNUS_A * temperature_c) / (MAGNUS_B + temperature_c);
    return (MAGNUS_B * gamma) / (MAGNUS_A - gamma);
}

double Humidity::absolute_humidity(const Temperature& temperature) const {
    const double temperature_c = temperature.celsius();
    const double kelvin = temperature_c + KELVIN_OFFSET;
    if (kelvin <= 0.0) {
        throw InvalidMeasurementException("Абсолютная влажность не определена при абсолютном нуле");
    }

    const double saturation_pressure = SATURATION_PRESSURE_FACTOR *
        std::exp((MAGNUS_ABSOLUTE_A * temperature_c) /
                 (MAGNUS_ABSOLUTE_B + temperature_c));
    return (percent_ / PERCENT_SCALE) * saturation_pressure *
           ABSOLUTE_HUMIDITY_FACTOR / kelvin;
}

bool Humidity::is_comfortable() const {
    return percent_ >= COMFORT_HUMIDITY_MIN && percent_ <= COMFORT_HUMIDITY_MAX;
}

std::string Humidity::classify() const {
    if (percent_ < COMFORT_HUMIDITY_MIN) {
        return "dry";
    }
    if (percent_ <= COMFORT_HUMIDITY_MAX) {
        return "comfortable";
    }
    return "humid";
}

double Humidity::percent() const {
    return percent_;
}
