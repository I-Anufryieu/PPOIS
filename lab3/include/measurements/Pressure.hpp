#pragma once

#include "Enums.hpp"

#include <string>

class Temperature;

class Pressure {
public:
    explicit Pressure(double hectopascals);

    double to_sea_level(double altitude_m, const Temperature& temperature) const;
    TrendDirection trend(const Pressure& previous) const;
    bool is_storm() const;
    std::string classify() const;

    double hectopascals() const;

private:
    double hectopascals_;
};
