#include "Hanger.hpp"

#include "TheatreException.hpp"

Hanger::Hanger(int number) : number_(number) {
    if (number_ <= 0) {
        throw TheatreException("Номер вешалки должен быть положительным");
    }
}

void Hanger::hang(int item_id) {
    if (is_occupied_) {
        throw TheatreException("Вешалка уже занята");
    }
    if (item_id <= 0) {
        throw TheatreException("Идентификатор вещи должен быть положительным");
    }
    is_occupied_ = true;
    item_id_ = item_id;
}

void Hanger::free() {
    if (!is_occupied_) {
        throw TheatreException("Вешалка уже свободна");
    }
    is_occupied_ = false;
    item_id_ = 0;
}

bool Hanger::is_free() const {
    return !is_occupied_;
}

int Hanger::get_number() const {
    return number_;
}

bool Hanger::is_occupied() const {
    return is_occupied_;
}

int Hanger::get_item_id() const {
    return item_id_;
}
