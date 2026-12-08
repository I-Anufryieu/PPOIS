#include "UvIndex.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <cmath>

UvIndex::UvIndex(double value)
    : value_(value) {
    if (!std::isfinite(value_) || value_ < MIN_UV_INDEX || value_ > MAX_UV_INDEX) {
        throw InvalidMeasurementException("УФ-индекс находится вне допустимого диапазона");
    }
}

RiskLevel UvIndex::risk_level() const {
    if (value_ < UV_MODERATE_LIMIT) {
        return RiskLevel::Low;
    }
    if (value_ < UV_HIGH_LIMIT) {
        return RiskLevel::Moderate;
    }
    if (value_ < UV_VERY_HIGH_LIMIT) {
        return RiskLevel::High;
    }
    if (value_ < UV_EXTREME_LIMIT) {
        return RiskLevel::VeryHigh;
    }
    return RiskLevel::Extreme;
}

bool UvIndex::is_harmful() const {
    return value_ >= UV_MODERATE_LIMIT;
}

std::string UvIndex::protection_advice() const {
    switch (risk_level()) {
        case RiskLevel::Low:
            return "no protection needed";
        case RiskLevel::Moderate:
            return "wear sunglasses";
        case RiskLevel::High:
            return "use sunscreen and a hat";
        case RiskLevel::VeryHigh:
            return "avoid midday sun";
        case RiskLevel::Extreme:
            return "stay indoors";
    }
    return "unknown";
}

double UvIndex::value() const {
    return value_;
}
