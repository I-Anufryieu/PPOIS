#include "Coordinates.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

namespace {

double to_radians(double degrees) {
    return degrees * PI / 180.0;
}

char latitude_hemisphere(double latitude) {
    return latitude >= 0.0 ? 'N' : 'S';
}

char longitude_hemisphere(double longitude) {
    return longitude >= 0.0 ? 'E' : 'W';
}

std::string format_component(double value) {
    const double absolute = std::fabs(value);
    const long long total_tenths = std::llround(absolute * 36000.0);
    const long long degrees = total_tenths / 36000;
    const long long remainder = total_tenths % 36000;
    const long long minutes = remainder / 600;
    const double seconds = static_cast<double>(remainder % 600) / 10.0;

    std::ostringstream stream;
    stream << degrees << "d" << minutes << "m"
           << std::fixed << std::setprecision(1) << seconds << "s";
    return stream.str();
}

}

Coordinates::Coordinates(double latitude, double longitude, double altitude_m)
    : latitude_(latitude), longitude_(longitude), altitude_m_(altitude_m) {
    if (latitude_ < MIN_LATITUDE || latitude_ > MAX_LATITUDE) {
        throw InvalidCoordinatesException("Широта должна быть в диапазоне от -90 до 90");
    }
    if (longitude_ < MIN_LONGITUDE || longitude_ > MAX_LONGITUDE) {
        throw InvalidCoordinatesException("Долгота должна быть в диапазоне от -180 до 180");
    }
    if (altitude_m_ < MIN_ALTITUDE_M || altitude_m_ > MAX_ALTITUDE_M) {
        throw InvalidCoordinatesException("Высота находится вне допустимого диапазона");
    }
}

double Coordinates::distance_to(const Coordinates& other) const {
    const double latitude_from = to_radians(latitude_);
    const double latitude_to = to_radians(other.latitude_);
    const double delta_latitude = to_radians(other.latitude_ - latitude_);
    const double delta_longitude = to_radians(other.longitude_ - longitude_);

    const double latitude_term = std::sin(delta_latitude / 2.0);
    const double longitude_term = std::sin(delta_longitude / 2.0);
    const double haversine = latitude_term * latitude_term +
        std::cos(latitude_from) * std::cos(latitude_to) *
        longitude_term * longitude_term;

    const double clamped = std::max(0.0, std::min(1.0, haversine));
    const double central_angle = 2.0 * std::atan2(std::sqrt(clamped), std::sqrt(1.0 - clamped));
    return EARTH_RADIUS_KM * central_angle;
}

bool Coordinates::is_within_radius(const Coordinates& center, double radius_km) const {
    if (radius_km < 0.0) {
        throw InvalidCoordinatesException("Радиус поиска не может быть отрицательным");
    }
    return distance_to(center) <= radius_km;
}

std::string Coordinates::format_dms() const {
    std::ostringstream stream;
    stream << format_component(latitude_) << " " << latitude_hemisphere(latitude_)
           << ", " << format_component(longitude_) << " "
           << longitude_hemisphere(longitude_);
    return stream.str();
}

std::string Coordinates::hemisphere() const {
    std::string result;
    result += latitude_hemisphere(latitude_);
    result += ", ";
    result += longitude_hemisphere(longitude_);
    return result;
}

double Coordinates::latitude() const {
    return latitude_;
}

double Coordinates::longitude() const {
    return longitude_;
}

double Coordinates::altitude_m() const {
    return altitude_m_;
}
