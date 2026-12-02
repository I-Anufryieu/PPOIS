#include "Scenographer.hpp"

#include "TheatreException.hpp"

#include <utility>

Scenographer::Scenographer(int employee_id, std::string full_name, int birth_year,
                           std::string phone, std::string email, double salary, int hire_year,
                           std::string specialization, int portfolio_size)
    : Employee(employee_id, std::move(full_name), birth_year, std::move(phone),
               std::move(email), "Художник", salary, hire_year),
      specialization_(std::move(specialization)),
      portfolio_size_(portfolio_size) {
    if (specialization_.empty()) {
        throw TheatreException("Специализация художника не может быть пустой");
    }
    if (portfolio_size_ < 0) {
        throw TheatreException("Размер портфолио не может быть отрицательным");
    }
}

bool Scenographer::can_design(const std::string& specialization) const {
    if (specialization.empty()) {
        throw TheatreException("Специализация не может быть пустой");
    }
    return specialization_ == specialization;
}

void Scenographer::add_work(const std::string& title) {
    if (title.empty()) {
        throw TheatreException("Название работы не может быть пустым");
    }
    ++portfolio_size_;
}

void Scenographer::start_project(const std::string& title) {
    if (title.empty()) {
        throw TheatreException("Название проекта не может быть пустым");
    }
    if (!is_available_) {
        throw TheatreException("Художник уже занят проектом");
    }
    is_available_ = false;
    current_project_ = title;
}

void Scenographer::finish_project() {
    if (is_available_) {
        throw TheatreException("Художник не занят проектом");
    }
    is_available_ = true;
    current_project_.clear();
}

const std::string& Scenographer::get_specialization() const {
    return specialization_;
}

int Scenographer::get_portfolio_size() const {
    return portfolio_size_;
}

bool Scenographer::is_available() const {
    return is_available_;
}

const std::string& Scenographer::get_current_project() const {
    return current_project_;
}
