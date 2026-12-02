#include "Reservation.hpp"

#include "Constants.hpp"
#include "TheatreException.hpp"

#include <utility>

namespace {

void require_positive(int value, const char* message) {
    if (value <= 0) {
        throw TheatreException(message);
    }
}

void require_not_empty(const std::string& value, const char* message) {
    if (value.empty()) {
        throw TheatreException(message);
    }
}

}

Reservation::Reservation(int reservation_id, std::string spectator_name, std::string zone_name,
                         int row, int seat_number, int hold_hours)
    : reservation_id_(reservation_id), spectator_name_(std::move(spectator_name)),
      zone_name_(std::move(zone_name)), row_(row), seat_number_(seat_number),
      hold_hours_(hold_hours) {
    require_positive(reservation_id_, "Идентификатор резерва должен быть положительным");
    require_not_empty(spectator_name_, "Имя зрителя в резерве не может быть пустым");
    require_not_empty(zone_name_, "Название зоны в резерве не может быть пустым");
    require_positive(row_, "Номер ряда в резерве должен быть положительным");
    require_positive(seat_number_, "Номер места в резерве должен быть положительным");
    require_positive(hold_hours_, "Срок резерва должен быть положительным");
}

void Reservation::confirm() {
    if (is_confirmed_) {
        throw TheatreException("Резерв уже подтверждён");
    }
    is_confirmed_ = true;
}

void Reservation::cancel() {
    if (!is_confirmed_) {
        throw TheatreException("Резерв не подтверждён");
    }
    is_confirmed_ = false;
}

void Reservation::extend(int hours) {
    if (hours <= 0) {
        throw TheatreException("Продление резерва должно быть положительным");
    }
    hold_hours_ += hours;
}

bool Reservation::is_expired(int elapsed_hours) const {
    if (elapsed_hours < 0) {
        throw TheatreException("Прошедшее время не может быть отрицательным");
    }
    return elapsed_hours >= hold_hours_;
}

double Reservation::calculate_deposit(double price) const {
    if (price <= 0.0) {
        throw TheatreException("Цена должна быть положительной");
    }
    return price * theatre::RESERVATION_DEPOSIT_PERCENT / theatre::PERCENT_SCALE;
}

int Reservation::get_reservation_id() const {
    return reservation_id_;
}

const std::string& Reservation::get_spectator_name() const {
    return spectator_name_;
}

const std::string& Reservation::get_zone_name() const {
    return zone_name_;
}

int Reservation::get_row() const {
    return row_;
}

int Reservation::get_seat_number() const {
    return seat_number_;
}

bool Reservation::is_confirmed() const {
    return is_confirmed_;
}

int Reservation::get_hold_hours() const {
    return hold_hours_;
}
