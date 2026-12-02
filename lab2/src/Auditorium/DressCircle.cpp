#include "DressCircle.hpp"

#include "Constants.hpp"

DressCircle::DressCircle(int row_count, int seats_per_row)
    : AuditoriumZone("Бельэтаж", row_count, seats_per_row) {
}

const std::string& DressCircle::get_zone_type() const {
    static const std::string zone_type = "бельэтаж";
    return zone_type;
}

double DressCircle::get_price_multiplier() const {
    return theatre::DRESS_CIRCLE_PRICE_MULTIPLIER;
}
