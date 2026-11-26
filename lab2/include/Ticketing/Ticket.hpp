#pragma once

#include "Discount.hpp"

#include <string>

class Ticket {
public:
    Ticket(int ticket_id, std::string zone_name, int row, int seat_number, double base_price);
    ~Ticket() = default;

    void sell();
    void refund();
    double calculate_final_price() const;
    void apply_discount(const Discount& discount);
    bool is_valid() const;

    int get_ticket_id() const;
    const std::string& get_zone_name() const;
    int get_row() const;
    int get_seat_number() const;
    double get_base_price() const;
    int get_discount_percent() const;
    bool is_sold() const;

private:
    int ticket_id_;
    std::string zone_name_;
    int row_;
    int seat_number_;
    double base_price_;
    int discount_percent_ = 0;
    bool is_sold_ = false;
};
