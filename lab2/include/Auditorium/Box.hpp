#pragma once

#include "AuditoriumZone.hpp"

#include <string>

class Box : public AuditoriumZone {
public:
    Box(int box_number, int seat_count);
    ~Box() override = default;

    int get_box_number() const;
    const std::string& get_zone_type() const override;
    double get_price_multiplier() const override;

private:
    int box_number_;
};
