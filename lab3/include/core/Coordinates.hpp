#pragma once

#include <string>

class Coordinates {
public:
    Coordinates(double latitude, double longitude, double altitude_m = 0.0);

    double distance_to(const Coordinates& other) const;
    bool is_within_radius(const Coordinates& center, double radius_km) const;
    std::string format_dms() const;
    std::string hemisphere() const;

    double latitude() const;
    double longitude() const;
    double altitude_m() const;

private:
    double latitude_;
    double longitude_;
    double altitude_m_;
};
