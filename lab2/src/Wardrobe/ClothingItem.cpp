#include "ClothingItem.hpp"

#include "TheatreException.hpp"

#include <utility>

namespace {

const char* clothing_type_name(ClothingType type) {
    switch (type) {
        case ClothingType::Coat:
            return "Пальто";
        case ClothingType::Jacket:
            return "Куртка";
        case ClothingType::Umbrella:
            return "Зонт";
        case ClothingType::Hat:
            return "Шляпа";
        case ClothingType::Bag:
            return "Сумка";
        default:
            return "Другое";
    }
}

}

ClothingItem::ClothingItem(int item_id, ClothingType type, std::string description)
    : item_id_(item_id), type_(type), description_(std::move(description)) {
    if (item_id_ <= 0) {
        throw TheatreException("Идентификатор вещи должен быть положительным");
    }
    if (description_.empty()) {
        throw TheatreException("Описание вещи не может быть пустым");
    }
}

void ClothingItem::store() {
    if (is_stored_) {
        throw TheatreException("Вещь уже сдана в гардероб");
    }
    is_stored_ = true;
}

void ClothingItem::return_to_owner() {
    if (!is_stored_) {
        throw TheatreException("Вещь ещё не сдана в гардероб");
    }
    is_stored_ = false;
}

std::string ClothingItem::describe() const {
    std::string type_name = clothing_type_name(type_);
    return type_name + ": " + description_;
}

bool ClothingItem::matches_type(ClothingType type) const {
    return type_ == type;
}

int ClothingItem::get_item_id() const {
    return item_id_;
}

ClothingType ClothingItem::get_type() const {
    return type_;
}

const std::string& ClothingItem::get_description() const {
    return description_;
}

bool ClothingItem::is_stored() const {
    return is_stored_;
}
