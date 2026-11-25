#include "Actor.hpp"

#include "TheatreException.hpp"

#include <utility>

Actor::Actor(int employee_id, std::string full_name, int birth_year, std::string phone,
             std::string email, double salary, int hire_year, std::string voice_type,
             int experience_years, int height_cm)
    : Employee(employee_id, std::move(full_name), birth_year, std::move(phone),
               std::move(email), "Актёр", salary, hire_year),
      voice_type_(std::move(voice_type)),
      experience_years_(experience_years),
      height_cm_(height_cm) {
    if (voice_type_.empty()) {
        throw TheatreException("Тип голоса не может быть пустым");
    }
    if (experience_years_ < 0) {
        throw TheatreException("Опыт актёра не может быть отрицательным");
    }
    if (height_cm_ <= 0) {
        throw TheatreException("Рост актёра должен быть положительным");
    }
}

bool Actor::can_play_role(const std::string& role_name, int min_height_cm) const {
    if (role_name.empty()) {
        throw TheatreException("Название роли не может быть пустым");
    }
    if (min_height_cm <= 0) {
        throw TheatreException("Минимальный рост должен быть положительным");
    }
    return is_available_ && height_cm_ >= min_height_cm;
}

void Actor::take_role(const std::string& role_name) {
    if (role_name.empty()) {
        throw TheatreException("Название роли не может быть пустым");
    }
    if (!is_available_) {
        throw TheatreException("Актёр уже занят другой ролью");
    }
    is_available_ = false;
    current_role_ = role_name;
}

void Actor::finish_role() {
    if (is_available_) {
        throw TheatreException("Актёр не занят ни одной ролью");
    }
    is_available_ = true;
    current_role_.clear();
}

void Actor::add_experience(int years) {
    if (years <= 0) {
        throw TheatreException("Количество лет опыта должно быть положительным");
    }
    experience_years_ += years;
}

const std::string& Actor::get_voice_type() const {
    return voice_type_;
}

int Actor::get_experience_years() const {
    return experience_years_;
}

int Actor::get_height_cm() const {
    return height_cm_;
}

bool Actor::is_available() const {
    return is_available_;
}

const std::string& Actor::get_current_role() const {
    return current_role_;
}
