#pragma once

#include "AuditoriumZone.hpp"

#include <string>

class DressCircle : public AuditoriumZone {
public:
    DressCircle(int row_count, int seats_per_row);
    ~DressCircle() override = default;

    const std::string& get_zone_type() const override;
    double get_price_multiplier() const override;
};
