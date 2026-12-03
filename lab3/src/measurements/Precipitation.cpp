#include "Precipitation.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <cmath>

Precipitation::Precipitation(double amount_mm, PrecipitationType type)
    : amount_mm_(amount_mm), type_(type) {
    if (!std::isfinite(amount_mm_) || amount_mm_ < MIN_PRECIPITATION_MM ||
        amount_mm_ > MAX_PRECIPITATION_MM) {
        throw InvalidMeasurementException("Количество осадков находится вне допустимого диапазона");
    }
}

std::string Precipitation::intensity() const {
    if (amount_mm_ <= 0.0) {
        return "none";
    }
    if (amount_mm_ < LIGHT_PRECIPITATION_MM) {
        return "light";
    }
    if (amount_mm_ < MODERATE_PRECIPITATION_MM) {
        return "moderate";
    }
    if (amount_mm_ < HEAVY_PRECIPITATION_MM) {
        return "heavy";
    }
    return "extreme";
}

std::string Precipitation::classify() const {
    return to_string(type_) + " " + intensity();
}

bool Precipitation::is_snow() const {
    return type_ == PrecipitationType::Snow;
}

Precipitation Precipitation::accumulate(const Precipitation& other) const {
    PrecipitationType result_type = type_;
    if (type_ == PrecipitationType::None) {
        result_type = other.type_;
    } else if (other.type_ != PrecipitationType::None && other.type_ != type_) {
        result_type = PrecipitationType::Rain;
    }
    return Precipitation(amount_mm_ + other.amount_mm_, result_type);
}

Precipitation Precipitation::merge(const Precipitation& other) const {
    if (other.amount_mm_ > amount_mm_) {
        return other;
    }
    if (amount_mm_ > other.amount_mm_) {
        return *this;
    }
    if (type_ == other.type_) {
        return *this;
    }
    return Precipitation(amount_mm_, PrecipitationType::Rain);
}

double Precipitation::amount_mm() const {
    return amount_mm_;
}

PrecipitationType Precipitation::type() const {
    return type_;
}
