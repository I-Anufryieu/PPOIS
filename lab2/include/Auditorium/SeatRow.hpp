#pragma once

#include "Seat.hpp"

#include <vector>

class SeatRow {
public:
    SeatRow(int number, int seat_count);
    ~SeatRow() = default;

    Seat& find_seat(int seat_number);
    int count_available() const;
    void reserve_seat(int seat_number);

    int get_number() const;
    int get_capacity() const;
    const std::vector<Seat>& get_seats() const;

private:
    int number_;
    std::vector<Seat> seats_;
};
