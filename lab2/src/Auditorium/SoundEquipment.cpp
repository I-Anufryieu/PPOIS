#include "SoundEquipment.hpp"

#include "TheatreException.hpp"

#include <utility>

SoundEquipment::SoundEquipment(std::string name, int max_volume_db)
    : name_(std::move(name)), max_volume_db_(max_volume_db) {
    if (name_.empty()) {
        throw TheatreException("Название звукового оборудования не может быть пустым");
    }
    if (max_volume_db_ <= 0) {
        throw TheatreException("Максимальная громкость должна быть положительной");
    }
}

void SoundEquipment::turn_on() {
    if (is_on_) {
        throw TheatreException("Звуковое оборудование уже включено");
    }
    is_on_ = true;
}

void SoundEquipment::turn_off() {
    if (!is_on_) {
        throw TheatreException("Звуковое оборудование уже выключено");
    }
    is_on_ = false;
}

void SoundEquipment::set_volume(int volume_db) {
    if (volume_db < 0) {
        throw TheatreException("Громкость не может быть отрицательной");
    }
    if (volume_db > max_volume_db_) {
        throw TheatreException("Громкость превышает максимально допустимую");
    }
    current_volume_db_ = volume_db;
}

bool SoundEquipment::is_working() const {
    return is_on_ && current_volume_db_ > 0;
}

const std::string& SoundEquipment::get_name() const {
    return name_;
}

int SoundEquipment::get_max_volume_db() const {
    return max_volume_db_;
}

int SoundEquipment::get_current_volume_db() const {
    return current_volume_db_;
}

bool SoundEquipment::is_on() const {
    return is_on_;
}
