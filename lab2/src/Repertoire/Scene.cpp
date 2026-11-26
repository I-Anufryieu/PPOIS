#include "Scene.hpp"

#include "Constants.hpp"
#include "TheatreException.hpp"

#include <utility>

Scene::Scene(int number, std::string title, int duration_minutes, std::string required_scenery)
    : number_(number), title_(std::move(title)), duration_minutes_(duration_minutes),
      required_scenery_(std::move(required_scenery)) {
    if (number_ <= 0) {
        throw TheatreException("Номер сцены должен быть положительным");
    }
    if (title_.empty()) {
        throw TheatreException("Название сцены не может быть пустым");
    }
    if (duration_minutes_ <= 0) {
        throw TheatreException("Длительность сцены должна быть положительной");
    }
    if (required_scenery_.empty()) {
        throw TheatreException("Декорация сцены не может быть пустой");
    }
}

void Scene::change_duration(int minutes) {
    if (minutes <= 0) {
        throw TheatreException("Длительность сцены должна быть положительной");
    }
    duration_minutes_ = minutes;
}

bool Scene::matches_scenery(const std::string& scenery) const {
    return required_scenery_ == scenery;
}

bool Scene::is_long() const {
    return duration_minutes_ >= theatre::LONG_SCENE_MINUTES;
}

int Scene::get_number() const {
    return number_;
}

const std::string& Scene::get_title() const {
    return title_;
}

int Scene::get_duration_minutes() const {
    return duration_minutes_;
}

const std::string& Scene::get_required_scenery() const {
    return required_scenery_;
}
