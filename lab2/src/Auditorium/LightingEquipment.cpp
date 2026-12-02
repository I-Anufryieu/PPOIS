#include "LightingEquipment.hpp"

#include "Constants.hpp"
#include "TheatreException.hpp"

#include <utility>

LightingEquipment::LightingEquipment(std::string name, std::string color)
    : name_(std::move(name)), color_(std::move(color)) {
    if (name_.empty()) {
        throw TheatreException("Название светового оборудования не может быть пустым");
    }
    if (color_.empty()) {
        throw TheatreException("Цвет света не может быть пустым");
    }
}

void LightingEquipment::turn_on() {
    if (is_on_) {
        throw TheatreException("Световое оборудование уже включено");
    }
    is_on_ = true;
    intensity_percent_ = theatre::MAX_INTENSITY_PERCENT;
}

void LightingEquipment::turn_off() {
    if (!is_on_) {
        throw TheatreException("Световое оборудование уже выключено");
    }
    is_on_ = false;
    intensity_percent_ = theatre::MIN_INTENSITY_PERCENT;
}

void LightingEquipment::set_intensity(int percent) {
    if (percent < theatre::MIN_INTENSITY_PERCENT || percent > theatre::MAX_INTENSITY_PERCENT) {
        throw TheatreException("Интенсивность света вне допустимого диапазона");
    }
    intensity_percent_ = percent;
}

void LightingEquipment::change_color(const std::string& color) {
    if (color.empty()) {
        throw TheatreException("Цвет света не может быть пустым");
    }
    color_ = color;
}

const std::string& LightingEquipment::get_name() const {
    return name_;
}

const std::string& LightingEquipment::get_color() const {
    return color_;
}

int LightingEquipment::get_intensity_percent() const {
    return intensity_percent_;
}

bool LightingEquipment::is_on() const {
    return is_on_;
}
