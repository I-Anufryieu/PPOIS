#include "ParterreBoxes.hpp"

#include "Constants.hpp"

ParterreBoxes::ParterreBoxes(int box_count, int seats_per_box)
    : AuditoriumZone("Ложи партера", box_count, seats_per_box) {
}

void ParterreBoxes::add_box(int seats_per_box) {
    add_row(seats_per_box);
}

const std::string& ParterreBoxes::get_zone_type() const {
    static const std::string zone_type = "ложи партера";
    return zone_type;
}

double ParterreBoxes::get_price_multiplier() const {
    return theatre::PARTERRE_BOXES_PRICE_MULTIPLIER;
}
