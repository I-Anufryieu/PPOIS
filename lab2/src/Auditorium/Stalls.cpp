#include "Stalls.hpp"

#include "Constants.hpp"

Stalls::Stalls(int row_count, int seats_per_row)
    : AuditoriumZone("Партер", row_count, seats_per_row) {
}

const std::string& Stalls::get_zone_type() const {
    static const std::string zone_type = "партер";
    return zone_type;
}

double Stalls::get_price_multiplier() const {
    return theatre::STALLS_PRICE_MULTIPLIER;
}
