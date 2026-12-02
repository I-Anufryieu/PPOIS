#pragma once

#include "SeatRow.hpp"

#include <string>
#include <vector>

class AuditoriumZone {
public:
    AuditoriumZone(std::string name, int row_count, int seats_per_row);
    virtual ~AuditoriumZone() = default;

    void add_row(int seat_count);
    Seat& find_seat(int row_number, int seat_number);
    void reserve_seat(int row_number, int seat_number);
    int count_available_seats() const;
    int get_capacity() const;
    bool is_full() const;
    double calculate_seat_price(double base_price) const;

    const std::string& get_name() const;
    int get_row_count() const;
    const std::vector<SeatRow>& get_rows() const;

    virtual const std::string& get_zone_type() const = 0;
    virtual double get_price_multiplier() const = 0;

private:
    std::string name_;
    std::vector<SeatRow> rows_;
};
