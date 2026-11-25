#include "Director.hpp"

#include "TheatreException.hpp"

#include <utility>

Director::Director(int employee_id, std::string full_name, int birth_year, std::string phone,
                   std::string email, double salary, int hire_year, std::string style,
                   int directed_performances)
    : Employee(employee_id, std::move(full_name), birth_year, std::move(phone),
               std::move(email), "Режиссёр", salary, hire_year),
      style_(std::move(style)),
      directed_performances_(directed_performances) {
    if (style_.empty()) {
        throw TheatreException("Режиссёрский стиль не может быть пустым");
    }
    if (directed_performances_ < 0) {
        throw TheatreException("Количество постановок не может быть отрицательным");
    }
}

bool Director::accepts_style(const std::string& style) const {
    if (style.empty()) {
        throw TheatreException("Режиссёрский стиль не может быть пустым");
    }
    return style_ == style;
}

void Director::start_production(const std::string& title) {
    if (title.empty()) {
        throw TheatreException("Название постановки не может быть пустым");
    }
    if (!is_available_) {
        throw TheatreException("Режиссёр уже занят постановкой");
    }
    is_available_ = false;
    current_production_ = title;
}

void Director::finish_production() {
    if (is_available_) {
        throw TheatreException("Режиссёр не занят постановкой");
    }
    is_available_ = true;
    current_production_.clear();
    ++directed_performances_;
}

void Director::change_style(const std::string& new_style) {
    if (new_style.empty()) {
        throw TheatreException("Режиссёрский стиль не может быть пустым");
    }
    style_ = new_style;
}

const std::string& Director::get_style() const {
    return style_;
}

int Director::get_directed_performances() const {
    return directed_performances_;
}

bool Director::is_available() const {
    return is_available_;
}

const std::string& Director::get_current_production() const {
    return current_production_;
}
