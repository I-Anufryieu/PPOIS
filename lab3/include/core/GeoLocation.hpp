#pragma once

#include "Coordinates.hpp"
#include "TimeZone.hpp"

#include <string>

class GeoLocation {
public:
    GeoLocation(std::string name, Coordinates coordinates, TimeZone time_zone,
                std::string country, std::string region);

    bool is_valid() const;
    double distance_to(const GeoLocation& other) const;
    bool is_same_area(const GeoLocation& other) const;
    std::string describe() const;

    const std::string& name() const;
    const Coordinates& coordinates() const;
    const TimeZone& time_zone() const;
    const std::string& country() const;
    const std::string& region() const;

private:
    std::string name_;
    Coordinates coordinates_;
    TimeZone time_zone_;
    std::string country_;
    std::string region_;
};
