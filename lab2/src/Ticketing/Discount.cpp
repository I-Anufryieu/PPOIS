#include "Discount.hpp"

#include "Constants.hpp"
#include "InvalidDiscountException.hpp"
#include "TheatreException.hpp"

#include <utility>

Discount::Discount(std::string name, int percent, int min_age)
    : name_(std::move(name)), percent_(percent), min_age_(min_age) {
    if (name_.empty()) {
        throw TheatreException("Название скидки не может быть пустым");
    }
    if (percent_ < theatre::MIN_DISCOUNT_PERCENT || percent_ > theatre::MAX_DISCOUNT_PERCENT) {
        throw InvalidDiscountException("Процент скидки вне допустимого диапазона");
    }
    if (min_age_ < 0) {
        throw TheatreException("Минимальный возраст не может быть отрицательным");
    }
}

double Discount::apply_to(double price) const {
    if (price <= 0.0) {
        throw TheatreException("Цена должна быть положительной");
    }
    if (!is_active_) {
        throw InvalidDiscountException("Скидка не активна");
    }
    double discount_share = static_cast<double>(percent_) / theatre::PERCENT_SCALE;
    return price * (1.0 - discount_share);
}

void Discount::activate() {
    if (is_active_) {
        throw TheatreException("Скидка уже активна");
    }
    is_active_ = true;
}

void Discount::deactivate() {
    if (!is_active_) {
        throw TheatreException("Скидка уже неактивна");
    }
    is_active_ = false;
}

bool Discount::is_applicable(int age) const {
    if (age < 0) {
        throw TheatreException("Возраст не может быть отрицательным");
    }
    return is_active_ && age >= min_age_;
}

void Discount::change_percent(int percent) {
    if (percent < theatre::MIN_DISCOUNT_PERCENT || percent > theatre::MAX_DISCOUNT_PERCENT) {
        throw InvalidDiscountException("Процент скидки вне допустимого диапазона");
    }
    percent_ = percent;
}

const std::string& Discount::get_name() const {
    return name_;
}

int Discount::get_percent() const {
    return percent_;
}

bool Discount::is_active() const {
    return is_active_;
}

int Discount::get_min_age() const {
    return min_age_;
}
