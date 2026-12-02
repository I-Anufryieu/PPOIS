#include "TicketOffice.hpp"

#include "Constants.hpp"
#include "InvalidTicketException.hpp"
#include "TheatreException.hpp"
#include "TicketOfficeClosedException.hpp"

#include <utility>

TicketOffice::TicketOffice(std::string name) : name_(std::move(name)) {
    if (name_.empty()) {
        throw TheatreException("Название кассы не может быть пустым");
    }
}

void TicketOffice::open() {
    if (is_open_) {
        throw TheatreException("Касса уже открыта");
    }
    is_open_ = true;
}

void TicketOffice::close() {
    if (!is_open_) {
        throw TheatreException("Касса уже закрыта");
    }
    is_open_ = false;
}

Ticket TicketOffice::sell_ticket(const std::string& zone_name, int row, int seat_number,
                                 double price) {
    if (!is_open_) {
        throw TicketOfficeClosedException("Касса закрыта, продажа билетов невозможна");
    }
    tickets_.emplace_back(next_ticket_id_, zone_name, row, seat_number, price);
    Ticket& ticket = tickets_.back();
    ticket.sell();
    ++next_ticket_id_;
    return ticket;
}

void TicketOffice::refund_ticket(int ticket_id) {
    if (!is_open_) {
        throw TicketOfficeClosedException("Касса закрыта, возврат билетов невозможен");
    }
    for (auto& ticket : tickets_) {
        if (ticket.get_ticket_id() == ticket_id) {
            ticket.refund();
            return;
        }
    }
    throw InvalidTicketException("Билет с таким идентификатором не найден");
}

Reservation TicketOffice::make_reservation(const std::string& spectator_name,
                                           const std::string& zone_name, int row,
                                           int seat_number) {
    if (!is_open_) {
        throw TicketOfficeClosedException("Касса закрыта, оформление резерва невозможно");
    }
    int reservation_id = static_cast<int>(reservations_.size()) + 1;
    reservations_.emplace_back(reservation_id, spectator_name, zone_name, row, seat_number,
                               theatre::DEFAULT_RESERVATION_HOLD_HOURS);
    return reservations_.back();
}

void TicketOffice::confirm_reservation(int reservation_id) {
    find_reservation(reservation_id).confirm();
}

void TicketOffice::cancel_reservation(int reservation_id) {
    find_reservation(reservation_id).cancel();
}

int TicketOffice::count_sold() const {
    int sold_count = 0;
    for (const auto& ticket : tickets_) {
        if (ticket.is_sold()) {
            ++sold_count;
        }
    }
    return sold_count;
}

Reservation& TicketOffice::find_reservation(int reservation_id) {
    for (auto& reservation : reservations_) {
        if (reservation.get_reservation_id() == reservation_id) {
            return reservation;
        }
    }
    throw TheatreException("Резерв с таким идентификатором не найден");
}

const std::string& TicketOffice::get_name() const {
    return name_;
}

bool TicketOffice::is_open() const {
    return is_open_;
}

const std::vector<Ticket>& TicketOffice::get_tickets() const {
    return tickets_;
}

const std::vector<Reservation>& TicketOffice::get_reservations() const {
    return reservations_;
}
