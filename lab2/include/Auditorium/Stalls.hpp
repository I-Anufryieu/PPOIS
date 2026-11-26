#pragma once

#include "AuditoriumZone.hpp"

#include <string>

class Stalls : public AuditoriumZone {
public:
    Stalls(int row_count, int seats_per_row);
    ~Stalls() override = default;

    const std::string& get_zone_type() const override;
    double get_price_multiplier() const override;
};
