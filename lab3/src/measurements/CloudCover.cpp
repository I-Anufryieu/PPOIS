#include "CloudCover.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <cmath>

CloudCover::CloudCover(double percent)
    : percent_(percent) {
    if (!std::isfinite(percent_) || percent_ < MIN_CLOUD_COVER_PERCENT ||
        percent_ > MAX_CLOUD_COVER_PERCENT) {
        throw InvalidMeasurementException("Облачность должна быть в диапазоне от 0 до 100");
    }
}

int CloudCover::oktas() const {
    return static_cast<int>(std::lround(percent_ / MAX_CLOUD_COVER_PERCENT * OKTAS_PER_SKY));
}

std::string CloudCover::classify() const {
    if (percent_ <= CLEAR_CLOUD_COVER_PERCENT) {
        return "clear";
    }
    if (percent_ <= FEW_CLOUD_COVER_PERCENT) {
        return "few";
    }
    if (percent_ <= SCATTERED_CLOUD_COVER_PERCENT) {
        return "scattered";
    }
    if (percent_ <= BROKEN_CLOUD_COVER_PERCENT) {
        return "broken";
    }
    return "overcast";
}

bool CloudCover::is_clear() const {
    return percent_ <= CLEAR_CLOUD_COVER_PERCENT;
}

bool CloudCover::is_overcast() const {
    return percent_ > BROKEN_CLOUD_COVER_PERCENT;
}

double CloudCover::percent() const {
    return percent_;
}
