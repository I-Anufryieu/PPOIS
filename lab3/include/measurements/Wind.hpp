#pragma once

#include <string>

class Temperature;

class Wind {
public:
    Wind(double speed_mps, double direction_degrees);

    int beaufort_scale() const;
    double chill(const Temperature& temperature) const;
    bool is_gust() const;
    Wind rotate(double degrees) const;
    std::string cardinal_direction() const;

    double speed_mps() const;
    double direction_degrees() const;

private:
    double speed_mps_;
    double direction_degrees_;
};
