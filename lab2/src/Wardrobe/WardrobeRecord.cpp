#include "WardrobeRecord.hpp"

#include "TheatreException.hpp"

WardrobeRecord::WardrobeRecord(int record_id, int item_id, int hanger_number, int token_number)
    : record_id_(record_id),
      item_id_(item_id),
      hanger_number_(hanger_number),
      token_number_(token_number) {
    if (record_id_ <= 0) {
        throw TheatreException("Идентификатор записи должен быть положительным");
    }
    if (item_id_ <= 0) {
        throw TheatreException("Идентификатор вещи должен быть положительным");
    }
    if (hanger_number_ <= 0) {
        throw TheatreException("Номер вешалки должен быть положительным");
    }
    if (token_number_ <= 0) {
        throw TheatreException("Номер номерка должен быть положительным");
    }
}

void WardrobeRecord::close_record() {
    if (!is_open_) {
        throw TheatreException("Запись уже закрыта");
    }
    is_open_ = false;
}

bool WardrobeRecord::matches_token(int token_number) const {
    return token_number_ == token_number;
}

int WardrobeRecord::get_record_id() const {
    return record_id_;
}

int WardrobeRecord::get_item_id() const {
    return item_id_;
}

int WardrobeRecord::get_hanger_number() const {
    return hanger_number_;
}

int WardrobeRecord::get_token_number() const {
    return token_number_;
}

bool WardrobeRecord::is_open() const {
    return is_open_;
}
