#include "Balcony.hpp"

#include "Constants.hpp"

Balcony::Balcony(int row_count, int seats_per_row)
    : AuditoriumZone("Балкон", row_count, seats_per_row) {
}

const std::string& Balcony::get_zone_type() const {
    static const std::string zone_type = "балкон";
    return zone_type;
}

double Balcony::get_price_multiplier() const {
    return theatre::BALCONY_PRICE_MULTIPLIER;
}
