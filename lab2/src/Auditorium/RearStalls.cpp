#include "RearStalls.hpp"

#include "Constants.hpp"

RearStalls::RearStalls(int row_count, int seats_per_row)
    : AuditoriumZone("Задние ряды партера", row_count, seats_per_row) {
}

const std::string& RearStalls::get_zone_type() const {
    static const std::string zone_type = "задние ряды партера";
    return zone_type;
}

double RearStalls::get_price_multiplier() const {
    return theatre::REAR_STALLS_PRICE_MULTIPLIER;
}
