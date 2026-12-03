#include "Pressure.hpp"

#include "Constants.hpp"
#include "Temperature.hpp"
#include "WeatherExceptions.hpp"

#include <cmath>

Pressure::Pressure(double hectopascals)
    : hectopascals_(hectopascals) {
    if (!std::isfinite(hectopascals_) || hectopascals_ < MIN_PRESSURE_HPA ||
        hectopascals_ > MAX_PRESSURE_HPA) {
        throw InvalidMeasurementException("Давление находится вне допустимого диапазона");
    }
}

double Pressure::to_sea_level(double altitude_m, const Temperature& temperature) const {
    if (!std::isfinite(altitude_m) || altitude_m < MIN_ALTITUDE_M ||
        altitude_m > MAX_ALTITUDE_M) {
        throw InvalidMeasurementException("Высота находится вне допустимого диапазона");
    }

    const double denominator = temperature.celsius() + KELVIN_OFFSET + LAPSE_RATE * altitude_m;
    if (denominator <= 0.0) {
        throw InvalidMeasurementException("Невозможно привести давление к уровню моря");
    }

    const double factor = std::pow(1.0 - (LAPSE_RATE * altitude_m) / denominator,
                                   -BAROMETRIC_EXPONENT);
    return hectopascals_ * factor;
}

TrendDirection Pressure::trend(const Pressure& previous) const {
    const double difference = hectopascals_ - previous.hectopascals_;
    if (difference > PRESSURE_TREND_THRESHOLD_HPA) {
        return TrendDirection::Rising;
    }
    if (difference < -PRESSURE_TREND_THRESHOLD_HPA) {
        return TrendDirection::Falling;
    }
    return TrendDirection::Stable;
}

bool Pressure::is_storm() const {
    return hectopascals_ <= STORM_PRESSURE_HPA;
}

std::string Pressure::classify() const {
    if (hectopascals_ < STORM_PRESSURE_HPA) {
        return "storm";
    }
    if (hectopascals_ < LOW_PRESSURE_HPA) {
        return "low";
    }
    if (hectopascals_ <= NORMAL_PRESSURE_HPA) {
        return "normal";
    }
    return "high";
}

double Pressure::hectopascals() const {
    return hectopascals_;
}
