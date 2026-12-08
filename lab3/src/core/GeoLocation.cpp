#include "GeoLocation.hpp"

#include "WeatherExceptions.hpp"

#include <utility>

GeoLocation::GeoLocation(std::string name, Coordinates coordinates, TimeZone time_zone,
                         std::string country, std::string region)
    : name_(std::move(name)), coordinates_(coordinates), time_zone_(std::move(time_zone)),
      country_(std::move(country)), region_(std::move(region)) {
    if (name_.empty()) {
        throw InvalidCoordinatesException("Название локации не может быть пустым");
    }
    if (country_.empty()) {
        throw InvalidCoordinatesException("Страна локации не может быть пустой");
    }
    if (region_.empty()) {
        throw InvalidCoordinatesException("Регион локации не может быть пустым");
    }
}

bool GeoLocation::is_valid() const {
    return !name_.empty() && !country_.empty() && !region_.empty() &&
           !time_zone_.name().empty();
}

double GeoLocation::distance_to(const GeoLocation& other) const {
    return coordinates_.distance_to(other.coordinates_);
}

bool GeoLocation::is_same_area(const GeoLocation& other) const {
    return country_ == other.country_ && region_ == other.region_;
}

std::string GeoLocation::describe() const {
    return name_ + " (" + country_ + ", " + region_ + ")";
}

const std::string& GeoLocation::name() const {
    return name_;
}

const Coordinates& GeoLocation::coordinates() const {
    return coordinates_;
}

const TimeZone& GeoLocation::time_zone() const {
    return time_zone_;
}

const std::string& GeoLocation::country() const {
    return country_;
}

const std::string& GeoLocation::region() const {
    return region_;
}
