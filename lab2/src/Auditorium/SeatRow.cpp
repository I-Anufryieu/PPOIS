#include "SeatRow.hpp"

#include "SeatNotFoundException.hpp"
#include "TheatreException.hpp"

SeatRow::SeatRow(int number, int seat_count) : number_(number) {
    if (number_ <= 0) {
        throw TheatreException("Номер ряда должен быть положительным");
    }
    if (seat_count <= 0) {
        throw TheatreException("Количество мест должно быть положительным");
    }
    seats_.reserve(seat_count);
    for (int seat_number = 1; seat_number <= seat_count; ++seat_number) {
        seats_.emplace_back(number_, seat_number);
    }
}

Seat& SeatRow::find_seat(int seat_number) {
    for (auto& seat : seats_) {
        if (seat.get_number() == seat_number) {
            return seat;
        }
    }
    throw SeatNotFoundException("Место не найдено");
}

int SeatRow::count_available() const {
    int total = 0;
    for (const auto& seat : seats_) {
        if (seat.is_available()) {
            ++total;
        }
    }
    return total;
}

void SeatRow::reserve_seat(int seat_number) {
    Seat& seat = find_seat(seat_number);
    seat.reserve();
}

int SeatRow::get_number() const {
    return number_;
}

int SeatRow::get_capacity() const {
    return static_cast<int>(seats_.size());
}

const std::vector<Seat>& SeatRow::get_seats() const {
    return seats_;
}
