#include "Stage.hpp"

#include "TheatreException.hpp"

#include <utility>

Stage::Stage(double width_m, double depth_m, double height_m)
    : width_m_(width_m), depth_m_(depth_m), height_m_(height_m) {
    if (width_m_ <= 0.0) {
        throw TheatreException("Ширина сцены должна быть положительной");
    }
    if (depth_m_ <= 0.0) {
        throw TheatreException("Глубина сцены должна быть положительной");
    }
    if (height_m_ <= 0.0) {
        throw TheatreException("Высота сцены должна быть положительной");
    }
}

bool Stage::can_host_scene(double width_m, double depth_m) const {
    if (width_m <= 0.0) {
        throw TheatreException("Ширина декорации должна быть положительной");
    }
    if (depth_m <= 0.0) {
        throw TheatreException("Глубина декорации должна быть положительной");
    }
    return width_m <= width_m_ && depth_m <= depth_m_;
}

void Stage::rotate() {
    is_rotating_ = !is_rotating_;
}

void Stage::set_scenery(const std::string& title) {
    if (title.empty()) {
        throw TheatreException("Название декорации не может быть пустым");
    }
    current_scenery_ = title;
}

void Stage::clear_scenery() {
    if (current_scenery_.empty()) {
        throw TheatreException("Декорация ещё не установлена");
    }
    current_scenery_.clear();
}

void Stage::install_sound(std::shared_ptr<SoundEquipment> equipment) {
    if (!equipment) {
        throw TheatreException("Звуковое оборудование не может быть пустым");
    }
    sound_ = std::move(equipment);
}

void Stage::install_lighting(std::shared_ptr<LightingEquipment> equipment) {
    if (!equipment) {
        throw TheatreException("Световое оборудование не может быть пустым");
    }
    lighting_ = std::move(equipment);
}

double Stage::calculate_area() const {
    return width_m_ * depth_m_;
}

double Stage::get_width_m() const {
    return width_m_;
}

double Stage::get_depth_m() const {
    return depth_m_;
}

double Stage::get_height_m() const {
    return height_m_;
}

bool Stage::is_rotating() const {
    return is_rotating_;
}

const std::string& Stage::get_current_scenery() const {
    return current_scenery_;
}

const std::shared_ptr<SoundEquipment>& Stage::get_sound() const {
    return sound_;
}

const std::shared_ptr<LightingEquipment>& Stage::get_lighting() const {
    return lighting_;
}
