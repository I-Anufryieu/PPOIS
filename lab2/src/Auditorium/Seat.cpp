#include "Seat.hpp"

#include "SeatAlreadySoldException.hpp"
#include "TheatreException.hpp"

#include <utility>

Seat::Seat(int row, int number) : row_(row), number_(number) {
    if (row_ <= 0) {
        throw TheatreException("Номер ряда должен быть положительным");
    }
    if (number_ <= 0) {
        throw TheatreException("Номер места должен быть положительным");
    }
}

void Seat::reserve() {
    if (is_issued_) {
        throw SeatAlreadySoldException("Место уже продано");
    }
    is_issued_ = true;
}

void Seat::release() {
    if (!is_issued_) {
        throw TheatreException("Место не занято");
    }
    is_issued_ = false;
}

bool Seat::is_available() const {
    return !is_issued_;
}

std::string Seat::get_label() const {
    return "Ряд " + std::to_string(row_) + ", место " + std::to_string(number_);
}

int Seat::get_row() const {
    return row_;
}

int Seat::get_number() const {
    return number_;
}

bool Seat::operator<(const Seat& other) const {
    if (row_ != other.row_) {
        return row_ < other.row_;
    }
    return number_ < other.number_;
}

bool Seat::operator==(const Seat& other) const {
    return row_ == other.row_ && number_ == other.number_;
}
