#include "PriceCategory.hpp"

#include "TheatreException.hpp"

#include <utility>

PriceCategory::PriceCategory(std::string name, double base_price)
    : name_(std::move(name)), base_price_(base_price) {
    if (name_.empty()) {
        throw TheatreException("Название ценовой категории не может быть пустым");
    }
    if (base_price_ <= 0.0) {
        throw TheatreException("Базовая цена должна быть положительной");
    }
}

double PriceCategory::calculate_for_multiplier(double multiplier) const {
    if (multiplier <= 0.0) {
        throw TheatreException("Множитель цены должен быть положительным");
    }
    return base_price_ * multiplier;
}

void PriceCategory::change_base_price(double price) {
    if (price <= 0.0) {
        throw TheatreException("Базовая цена должна быть положительной");
    }
    base_price_ = price;
}

const std::string& PriceCategory::get_name() const {
    return name_;
}

double PriceCategory::get_base_price() const {
    return base_price_;
}
