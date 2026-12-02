#include "CostumeDesigner.hpp"

#include "TheatreException.hpp"

#include <utility>

CostumeDesigner::CostumeDesigner(int employee_id, std::string full_name, int birth_year,
                                 std::string phone, std::string email, double salary,
                                 int hire_year, std::string style, int created_costumes)
    : Employee(employee_id, std::move(full_name), birth_year, std::move(phone),
               std::move(email), "Художник по костюмам", salary, hire_year),
      style_(std::move(style)),
      created_costumes_(created_costumes) {
    if (style_.empty()) {
        throw TheatreException("Стиль костюмов не может быть пустым");
    }
    if (created_costumes_ < 0) {
        throw TheatreException("Количество костюмов не может быть отрицательным");
    }
}

bool CostumeDesigner::matches_style(const std::string& style) const {
    if (style.empty()) {
        throw TheatreException("Стиль не может быть пустым");
    }
    return style_ == style;
}

void CostumeDesigner::start_costume(const std::string& performance_title) {
    if (performance_title.empty()) {
        throw TheatreException("Название спектакля не может быть пустым");
    }
    if (!is_available_) {
        throw TheatreException("Художник уже занят другим спектаклем");
    }
    is_available_ = false;
    current_performance_ = performance_title;
}

void CostumeDesigner::finish_costume() {
    if (is_available_) {
        throw TheatreException("Художник не занят ни одним спектаклем");
    }
    is_available_ = true;
    current_performance_.clear();
    ++created_costumes_;
}

void CostumeDesigner::change_style(const std::string& new_style) {
    if (new_style.empty()) {
        throw TheatreException("Стиль не может быть пустым");
    }
    style_ = new_style;
}

const std::string& CostumeDesigner::get_style() const {
    return style_;
}

int CostumeDesigner::get_created_costumes() const {
    return created_costumes_;
}

bool CostumeDesigner::is_available() const {
    return is_available_;
}

const std::string& CostumeDesigner::get_current_performance() const {
    return current_performance_;
}
