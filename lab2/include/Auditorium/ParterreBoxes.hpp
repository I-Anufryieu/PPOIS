#pragma once

#include "AuditoriumZone.hpp"

#include <string>

class ParterreBoxes : public AuditoriumZone {
public:
    ParterreBoxes(int box_count, int seats_per_box);
    ~ParterreBoxes() override = default;

    void add_box(int seats_per_box);
    const std::string& get_zone_type() const override;
    double get_price_multiplier() const override;
};
