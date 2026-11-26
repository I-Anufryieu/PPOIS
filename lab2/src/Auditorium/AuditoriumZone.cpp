#include "AuditoriumZone.hpp"

#include "SeatNotFoundException.hpp"
#include "TheatreException.hpp"

#include <utility>

AuditoriumZone::AuditoriumZone(std::string name, int row_count, int seats_per_row)
    : name_(std::move(name)) {
    if (name_.empty()) {
        throw TheatreException("Название зоны не может быть пустым");
    }
    if (row_count <= 0) {
        throw TheatreException("Количество рядов должно быть положительным");
    }
    if (seats_per_row <= 0) {
        throw TheatreException("Количество мест в ряду должно быть положительным");
    }
    for (int row_index = 0; row_index < row_count; ++row_index) {
        rows_.emplace_back(row_index + 1, seats_per_row);
    }
}

void AuditoriumZone::add_row(int seat_count) {
    if (seat_count <= 0) {
        throw TheatreException("Количество мест в ряду должно быть положительным");
    }
    int next_row_number = static_cast<int>(rows_.size()) + 1;
    rows_.emplace_back(next_row_number, seat_count);
}

Seat& AuditoriumZone::find_seat(int row_number, int seat_number) {
    for (auto& row : rows_) {
        if (row.get_number() == row_number) {
            return row.find_seat(seat_number);
        }
    }
    throw SeatNotFoundException("Ряд не найден в зоне");
}

void AuditoriumZone::reserve_seat(int row_number, int seat_number) {
    Seat& seat = find_seat(row_number, seat_number);
    seat.reserve();
}

int AuditoriumZone::count_available_seats() const {
    int available_seats = 0;
    for (const auto& row : rows_) {
        available_seats += row.count_available();
    }
    return available_seats;
}

int AuditoriumZone::get_capacity() const {
    int capacity = 0;
    for (const auto& row : rows_) {
        capacity += row.get_capacity();
    }
    return capacity;
}

bool AuditoriumZone::is_full() const {
    return count_available_seats() == 0;
}

double AuditoriumZone::calculate_seat_price(double base_price) const {
    if (base_price <= 0.0) {
        throw TheatreException("Базовая цена должна быть положительной");
    }
    return base_price * get_price_multiplier();
}

const std::string& AuditoriumZone::get_name() const {
    return name_;
}

int AuditoriumZone::get_row_count() const {
    return static_cast<int>(rows_.size());
}

const std::vector<SeatRow>& AuditoriumZone::get_rows() const {
    return rows_;
}
