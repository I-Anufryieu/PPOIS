#include "Temperature.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"
#include "Wind.hpp"

#include <cmath>

Temperature::Temperature(double celsius)
    : celsius_(celsius) {
    if (!std::isfinite(celsius_) || celsius_ < ABSOLUTE_ZERO_C ||
        celsius_ > MAX_TEMPERATURE_C) {
        throw InvalidMeasurementException("Температура находится вне допустимого диапазона");
    }
}

double Temperature::to_fahrenheit() const {
    return celsius_ * FAHRENHEIT_SCALE + FAHRENHEIT_OFFSET;
}

double Temperature::to_kelvin() const {
    return celsius_ + KELVIN_OFFSET;
}

Temperature Temperature::from_fahrenheit(double fahrenheit) {
    return Temperature((fahrenheit - FAHRENHEIT_OFFSET) / FAHRENHEIT_SCALE);
}

bool Temperature::is_freezing() const {
    return celsius_ <= FREEZING_POINT_C;
}

std::string Temperature::classify() const {
    if (celsius_ <= FREEZING_POINT_C) {
        return "freezing";
    }
    if (celsius_ <= COLD_TEMPERATURE_C) {
        return "cold";
    }
    if (celsius_ <= MILD_TEMPERATURE_C) {
        return "mild";
    }
    if (celsius_ <= WARM_TEMPERATURE_C) {
        return "warm";
    }
    return "hot";
}

double Temperature::feels_like(const Wind& wind) const {
    return wind.chill(*this);
}

double Temperature::celsius() const {
    return celsius_;
}
