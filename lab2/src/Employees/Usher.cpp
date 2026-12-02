#include "Usher.hpp"

#include "TheatreException.hpp"

#include <utility>

Usher::Usher(int employee_id, std::string full_name, int birth_year, std::string phone,
             std::string email, double salary, int hire_year, std::string section,
             int checked_tickets)
    : Employee(employee_id, std::move(full_name), birth_year, std::move(phone),
               std::move(email), "Билетёр", salary, hire_year),
      section_(std::move(section)),
      checked_tickets_(checked_tickets) {
    if (section_.empty()) {
        throw TheatreException("Сектор зала не может быть пустым");
    }
    if (checked_tickets_ < 0) {
        throw TheatreException("Количество проверенных билетов не может быть отрицательным");
    }
}

void Usher::start_duty() {
    if (is_on_duty_) {
        throw TheatreException("Билетёр уже на дежурстве");
    }
    is_on_duty_ = true;
}

void Usher::end_duty() {
    if (!is_on_duty_) {
        throw TheatreException("Билетёр не на дежурстве");
    }
    is_on_duty_ = false;
}

bool Usher::can_check_ticket(const std::string& section) const {
    if (section.empty()) {
        throw TheatreException("Сектор зала не может быть пустым");
    }
    return section_ == section;
}

void Usher::check_ticket() {
    if (!is_on_duty_) {
        throw TheatreException("Билетёр не на дежурстве");
    }
    ++checked_tickets_;
}

const std::string& Usher::get_section() const {
    return section_;
}

int Usher::get_checked_tickets() const {
    return checked_tickets_;
}

bool Usher::is_on_duty() const {
    return is_on_duty_;
}
