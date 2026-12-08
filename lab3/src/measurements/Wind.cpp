#include "Wind.hpp"

#include "Constants.hpp"
#include "Temperature.hpp"
#include "WeatherExceptions.hpp"

#include <array>
#include <cmath>

namespace {

constexpr std::array<const char*, COMPASS_SECTORS> COMPASS_DIRECTIONS = {
    "N", "NNE", "NE", "ENE", "E", "ESE", "SE", "SSE",
    "S", "SSW", "SW", "WSW", "W", "WNW", "NW", "NNW"
};

}

Wind::Wind(double speed_mps, double direction_degrees)
    : speed_mps_(speed_mps), direction_degrees_(direction_degrees) {
    if (!std::isfinite(speed_mps_) || speed_mps_ < MIN_WIND_SPEED_MPS ||
        speed_mps_ > MAX_WIND_SPEED_MPS) {
        throw InvalidMeasurementException("Скорость ветра находится вне допустимого диапазона");
    }
    if (!std::isfinite(direction_degrees_) ||
        direction_degrees_ < MIN_WIND_DIRECTION_DEGREES ||
        direction_degrees_ >= MAX_WIND_DIRECTION_DEGREES) {
        throw InvalidMeasurementException("Направление ветра должно быть в диапазоне [0, 360)");
    }
}

int Wind::beaufort_scale() const {
    for (std::size_t index = 0; index < BEAUFORT_LIMITS_MPS.size(); ++index) {
        if (speed_mps_ < BEAUFORT_LIMITS_MPS[index]) {
            return static_cast<int>(index);
        }
    }
    return static_cast<int>(BEAUFORT_LIMITS_MPS.size());
}

double Wind::chill(const Temperature& temperature) const {
    if (temperature.celsius() > WIND_CHILL_MIN_TEMP_C ||
        speed_mps_ <= WIND_CHILL_MIN_WIND_MPS) {
        return temperature.celsius();
    }

    const double wind_kmh = speed_mps_ * MPS_TO_KPH;
    const double wind_power = std::pow(wind_kmh, WIND_CHILL_POWER);
    return WIND_CHILL_FACTOR + WIND_CHILL_WIND_FACTOR * temperature.celsius() -
           WIND_CHILL_COEFFICIENT * wind_power +
           WIND_CHILL_TEMP_FACTOR * temperature.celsius() * wind_power;
}

bool Wind::is_gust() const {
    return speed_mps_ >= GUST_WIND_SPEED_MPS;
}

Wind Wind::rotate(double degrees) const {
    double rotated = std::fmod(direction_degrees_ + degrees, MAX_WIND_DIRECTION_DEGREES);
    if (rotated < MIN_WIND_DIRECTION_DEGREES) {
        rotated += MAX_WIND_DIRECTION_DEGREES;
    }
    return Wind(speed_mps_, rotated);
}

std::string Wind::cardinal_direction() const {
    const int index = static_cast<int>(std::lround(direction_degrees_ / COMPASS_SECTOR_DEGREES)) %
                      COMPASS_SECTORS;
    return COMPASS_DIRECTIONS[static_cast<std::size_t>(index)];
}

double Wind::speed_mps() const {
    return speed_mps_;
}

double Wind::direction_degrees() const {
    return direction_degrees_;
}
