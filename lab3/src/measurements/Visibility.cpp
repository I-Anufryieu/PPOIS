#include "Visibility.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <cmath>

Visibility::Visibility(double meters)
    : meters_(meters) {
    if (!std::isfinite(meters_) || meters_ < MIN_VISIBILITY_M ||
        meters_ > MAX_VISIBILITY_M) {
        throw InvalidMeasurementException("Видимость находится вне допустимого диапазона");
    }
}

double Visibility::kilometres() const {
    return meters_ / METERS_PER_KM;
}

std::string Visibility::classify() const {
    if (meters_ < FOG_VISIBILITY_M) {
        return "fog";
    }
    if (meters_ < POOR_VISIBILITY_M) {
        return "poor";
    }
    if (meters_ < MODERATE_VISIBILITY_M) {
        return "moderate";
    }
    if (meters_ < GOOD_VISIBILITY_M) {
        return "good";
    }
    return "excellent";
}

bool Visibility::is_poor() const {
    return meters_ < POOR_VISIBILITY_M;
}

bool Visibility::can_see(double distance_m) const {
    if (!std::isfinite(distance_m) || distance_m < 0.0) {
        throw InvalidMeasurementException("Расстояние наблюдения не может быть отрицательным");
    }
    return distance_m <= meters_;
}

double Visibility::meters() const {
    return meters_;
}
