#include "Curtain.hpp"

#include "TheatreException.hpp"

#include <utility>

Curtain::Curtain(std::string color, int opening_seconds)
    : color_(std::move(color)), opening_seconds_(opening_seconds) {
    if (color_.empty()) {
        throw TheatreException("Цвет занавеса не может быть пустым");
    }
    if (opening_seconds_ <= 0) {
        throw TheatreException("Время открытия занавеса должно быть положительным");
    }
}

void Curtain::open() {
    if (is_open_) {
        throw TheatreException("Занавес уже открыт");
    }
    is_open_ = true;
}

void Curtain::close() {
    if (!is_open_) {
        throw TheatreException("Занавес уже закрыт");
    }
    is_open_ = false;
}

void Curtain::toggle() {
    is_open_ = !is_open_;
}

void Curtain::change_color(const std::string& color) {
    if (color.empty()) {
        throw TheatreException("Цвет занавеса не может быть пустым");
    }
    color_ = color;
}

const std::string& Curtain::get_color() const {
    return color_;
}

bool Curtain::is_open() const {
    return is_open_;
}

int Curtain::get_opening_seconds() const {
    return opening_seconds_;
}
