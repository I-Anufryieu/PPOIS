#include "Theatre.hpp"

#include "TheatreException.hpp"

#include <utility>

Theatre::Theatre(std::string name, const Auditorium& auditorium, const TicketOffice& ticket_office,
                 const Wardrobe& wardrobe, const BoxOffice& box_office)
    : name_(std::move(name)),
      auditorium_(auditorium),
      ticket_office_(ticket_office),
      wardrobe_(wardrobe),
      box_office_(box_office) {
    if (name_.empty()) {
        throw TheatreException("Название театра не может быть пустым");
    }
}

void Theatre::open() {
    if (is_open_) {
        throw TheatreException("Театр уже открыт");
    }
    is_open_ = true;
}

void Theatre::close() {
    if (!is_open_) {
        throw TheatreException("Театр уже закрыт");
    }
    is_open_ = false;
}

Ticket Theatre::sell_ticket(const std::string& zone, int row, int seat, double price) {
    if (!is_open_) {
        throw TheatreException("Нельзя продать билет в закрытом театре");
    }
    return ticket_office_.sell_ticket(zone, row, seat, price);
}

WardrobeRecord Theatre::accept_to_wardrobe(int item_id, const std::string& description) {
    if (!is_open_) {
        throw TheatreException("Нельзя принять вещь в гардероб в закрытом театре");
    }
    return wardrobe_.accept_item(item_id, description);
}

int Theatre::total_capacity() const {
    return auditorium_.total_capacity();
}

bool Theatre::is_sold_out() const {
    return auditorium_.is_sold_out();
}

const std::string& Theatre::get_name() const {
    return name_;
}

const Auditorium& Theatre::get_auditorium() const {
    return auditorium_;
}

const TicketOffice& Theatre::get_ticket_office() const {
    return ticket_office_;
}

const Wardrobe& Theatre::get_wardrobe() const {
    return wardrobe_;
}

const BoxOffice& Theatre::get_box_office() const {
    return box_office_;
}

bool Theatre::is_open() const {
    return is_open_;
}