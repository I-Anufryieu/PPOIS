#include "Box.hpp"

#include "Constants.hpp"
#include "TheatreException.hpp"

Box::Box(int box_number, int seat_count)
    : AuditoriumZone("Ложа " + std::to_string(box_number), 1, seat_count),
      box_number_(box_number) {
    if (box_number_ <= 0) {
        throw TheatreException("Номер ложи должен быть положительным");
    }
}

int Box::get_box_number() const {
    return box_number_;
}

const std::string& Box::get_zone_type() const {
    static const std::string zone_type = "ложа";
    return zone_type;
}

double Box::get_price_multiplier() const {
    return theatre::BOX_PRICE_MULTIPLIER;
}
