#include "AirQuality.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

AirQuality::AirQuality(int air_quality_index)
    : air_quality_index_(air_quality_index) {
    if (air_quality_index_ < MIN_AIR_QUALITY_INDEX ||
        air_quality_index_ > MAX_AIR_QUALITY_INDEX) {
        throw InvalidMeasurementException("Индекс качества воздуха находится вне допустимого диапазона");
    }
}

std::string AirQuality::category() const {
    if (air_quality_index_ <= AQI_GOOD_LIMIT) {
        return "good";
    }
    if (air_quality_index_ <= AQI_MODERATE_LIMIT) {
        return "moderate";
    }
    if (air_quality_index_ <= AQI_SENSITIVE_LIMIT) {
        return "unhealthy for sensitive groups";
    }
    if (air_quality_index_ <= AQI_UNHEALTHY_LIMIT) {
        return "unhealthy";
    }
    if (air_quality_index_ <= AQI_VERY_UNHEALTHY_LIMIT) {
        return "very unhealthy";
    }
    return "hazardous";
}

RiskLevel AirQuality::health_risk() const {
    if (air_quality_index_ <= AQI_MODERATE_LIMIT) {
        return RiskLevel::Low;
    }
    if (air_quality_index_ <= AQI_SENSITIVE_LIMIT) {
        return RiskLevel::Moderate;
    }
    if (air_quality_index_ <= AQI_UNHEALTHY_LIMIT) {
        return RiskLevel::High;
    }
    if (air_quality_index_ <= AQI_VERY_UNHEALTHY_LIMIT) {
        return RiskLevel::VeryHigh;
    }
    return RiskLevel::Extreme;
}

bool AirQuality::is_healthy() const {
    return air_quality_index_ <= AQI_MODERATE_LIMIT;
}

int AirQuality::air_quality_index() const {
    return air_quality_index_;
}
