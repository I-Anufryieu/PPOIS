#pragma once

#include "AuditoriumZone.hpp"

#include <string>

class RearStalls : public AuditoriumZone {
public:
    RearStalls(int row_count, int seats_per_row);
    ~RearStalls() override = default;

    const std::string& get_zone_type() const override;
    double get_price_multiplier() const override;
};
