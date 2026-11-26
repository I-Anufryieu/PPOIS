#include "Ticket.hpp"

#include "Constants.hpp"
#include "InvalidDiscountException.hpp"
#include "InvalidTicketException.hpp"

#include <utility>

Ticket::Ticket(int ticket_id, std::string zone_name, int row, int seat_number, double base_price)
    : ticket_id_(ticket_id), zone_name_(std::move(zone_name)), row_(row), seat_number_(seat_number),
      base_price_(base_price) {
    if (ticket_id_ <= 0) {
        throw InvalidTicketException("Идентификатор билета должен быть положительным");
    }
    if (zone_name_.empty()) {
        throw InvalidTicketException("Название зоны в билете не может быть пустым");
    }
    if (row_ <= 0) {
        throw InvalidTicketException("Номер ряда в билете должен быть положительным");
    }
    if (seat_number_ <= 0) {
        throw InvalidTicketException("Номер места в билете должен быть положительным");
    }
    if (base_price_ <= 0.0) {
        throw InvalidTicketException("Цена билета должна быть положительной");
    }
}

void Ticket::sell() {
    if (is_sold_) {
        throw InvalidTicketException("Билет уже продан");
    }
    is_sold_ = true;
}

void Ticket::refund() {
    if (!is_sold_) {
        throw InvalidTicketException("Билет не был продан");
    }
    is_sold_ = false;
}

double Ticket::calculate_final_price() const {
    double discount_share = static_cast<double>(discount_percent_) / theatre::PERCENT_SCALE;
    return base_price_ * (1.0 - discount_share);
}

void Ticket::apply_discount(const Discount& discount) {
    if (is_sold_) {
        throw InvalidTicketException("Нельзя применить скидку к проданному билету");
    }
    if (!discount.is_active()) {
        throw InvalidDiscountException("Скидка не активна");
    }
    discount_percent_ = discount.get_percent();
}

bool Ticket::is_valid() const {
    return is_sold_ && calculate_final_price() > 0.0;
}

int Ticket::get_ticket_id() const {
    return ticket_id_;
}

const std::string& Ticket::get_zone_name() const {
    return zone_name_;
}

int Ticket::get_row() const {
    return row_;
}

int Ticket::get_seat_number() const {
    return seat_number_;
}

double Ticket::get_base_price() const {
    return base_price_;
}

int Ticket::get_discount_percent() const {
    return discount_percent_;
}

bool Ticket::is_sold() const {
    return is_sold_;
}
