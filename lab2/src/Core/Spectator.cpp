#include "Spectator.hpp"

#include "Constants.hpp"
#include "TheatreException.hpp"

#include <utility>

Spectator::Spectator(std::string full_name, int age)
    : full_name_(std::move(full_name)), age_(age) {
    if (full_name_.empty()) {
        throw TheatreException("Имя зрителя не может быть пустым");
    }
    if (age_ < 0) {
        throw TheatreException("Возраст зрителя не может быть отрицательным");
    }
}

Ticket Spectator::buy_ticket(TicketOffice& office, const std::string& zone, int row, int seat,
                             double price) {
    Ticket ticket = office.sell_ticket(zone, row, seat, price);
    ticket_id_ = ticket.get_ticket_id();
    return ticket;
}

void Spectator::accept_token(int token_number) {
    if (token_number <= 0) {
        throw TheatreException("Номер номерка должен быть положительным");
    }
    token_number_ = token_number;
}

void Spectator::enter_hall() {
    if (!has_ticket()) {
        throw TheatreException("Нельзя войти в зал без билета");
    }
    if (is_in_hall_) {
        throw TheatreException("Зритель уже находится в зале");
    }
    is_in_hall_ = true;
}

void Spectator::leave_hall() {
    if (!is_in_hall_) {
        throw TheatreException("Зритель не находится в зале");
    }
    is_in_hall_ = false;
}

bool Spectator::has_ticket() const {
    return ticket_id_ > 0;
}

bool Spectator::is_adult() const {
    return age_ >= theatre::ADULT_AGE;
}

const std::string& Spectator::get_full_name() const {
    return full_name_;
}

int Spectator::get_age() const {
    return age_;
}

int Spectator::get_ticket_id() const {
    return ticket_id_;
}

int Spectator::get_token_number() const {
    return token_number_;
}

bool Spectator::is_in_hall() const {
    return is_in_hall_;
}