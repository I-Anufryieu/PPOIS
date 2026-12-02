#include "Act.hpp"

#include "TheatreException.hpp"

#include <utility>

Act::Act(int number, std::string title) : number_(number), title_(std::move(title)) {
    if (number_ <= 0) {
        throw TheatreException("Номер действия должен быть положительным");
    }
    if (title_.empty()) {
        throw TheatreException("Название действия не может быть пустым");
    }
}

void Act::add_scene(Scene scene) {
    int scene_number = scene.get_number();
    for (const auto& existing : scenes_) {
        if (existing.get_number() == scene_number) {
            throw TheatreException("Сцена с таким номером уже добавлена");
        }
    }
    scenes_.push_back(std::move(scene));
}

int Act::total_duration() const {
    int duration = 0;
    for (const auto& scene : scenes_) {
        duration += scene.get_duration_minutes();
    }
    return duration;
}

Scene& Act::find_scene(int number) {
    for (auto& scene : scenes_) {
        if (scene.get_number() == number) {
            return scene;
        }
    }
    throw TheatreException("Сцена с таким номером не найдена");
}

int Act::get_number() const {
    return number_;
}

const std::string& Act::get_title() const {
    return title_;
}

const std::vector<Scene>& Act::get_scenes() const {
    return scenes_;
}
