#include "LightingEngineer.hpp"

#include "TheatreException.hpp"

#include <utility>

LightingEngineer::LightingEngineer(int employee_id, std::string full_name, int birth_year,
                                   std::string phone, std::string email, double salary,
                                   int hire_year, int prepared_schemes)
    : Employee(employee_id, std::move(full_name), birth_year, std::move(phone),
               std::move(email), "Художник по свету", salary, hire_year),
      prepared_schemes_(prepared_schemes) {
    if (prepared_schemes_ < 0) {
        throw TheatreException("Количество схем не может быть отрицательным");
    }
}

bool LightingEngineer::supports_scene(int required_schemes) const {
    if (required_schemes <= 0) {
        throw TheatreException("Требуемое количество схем должно быть положительным");
    }
    return prepared_schemes_ >= required_schemes;
}

void LightingEngineer::add_scheme() {
    ++prepared_schemes_;
}

void LightingEngineer::prepare_scheme(const std::string& scheme_name) {
    if (scheme_name.empty()) {
        throw TheatreException("Название схемы не может быть пустым");
    }
    if (!is_available_) {
        throw TheatreException("Художник по свету уже занят схемой");
    }
    is_available_ = false;
    current_scheme_ = scheme_name;
}

void LightingEngineer::release_scheme() {
    if (is_available_) {
        throw TheatreException("Художник по свету не занят схемой");
    }
    is_available_ = true;
    current_scheme_.clear();
}

int LightingEngineer::get_prepared_schemes() const {
    return prepared_schemes_;
}

bool LightingEngineer::is_available() const {
    return is_available_;
}

const std::string& LightingEngineer::get_current_scheme() const {
    return current_scheme_;
}
