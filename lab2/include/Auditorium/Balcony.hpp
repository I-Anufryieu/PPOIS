#pragma once

#include "AuditoriumZone.hpp"

#include <string>

class Balcony : public AuditoriumZone {
public:
    Balcony(int row_count, int seats_per_row);
    ~Balcony() override = default;

    const std::string& get_zone_type() const override;
    double get_price_multiplier() const override;
};
