#include "Genre.hpp"

#include "TheatreException.hpp"

#include <utility>

Genre::Genre(std::string name, std::string description)
    : name_(std::move(name)), description_(std::move(description)) {
    if (name_.empty()) {
        throw TheatreException("Название жанра не может быть пустым");
    }
    if (description_.empty()) {
        throw TheatreException("Описание жанра не может быть пустым");
    }
}

bool Genre::matches(const std::string& name) const {
    return name_ == name;
}

void Genre::change_description(const std::string& text) {
    if (text.empty()) {
        throw TheatreException("Описание жанра не может быть пустым");
    }
    description_ = text;
}

const std::string& Genre::get_name() const {
    return name_;
}

const std::string& Genre::get_description() const {
    return description_;
}
