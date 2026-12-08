#pragma once

#include "Enums.hpp"

#include <string>

class Precipitation {
public:
    Precipitation(double amount_mm, PrecipitationType type);

    std::string intensity() const;
    std::string classify() const;
    bool is_snow() const;
    Precipitation accumulate(const Precipitation& other) const;
    Precipitation merge(const Precipitation& other) const;

    double amount_mm() const;
    PrecipitationType type() const;

private:
    double amount_mm_;
    PrecipitationType type_;
};
