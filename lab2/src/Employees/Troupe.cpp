#include "Troupe.hpp"

#include "ActorUnavailableException.hpp"
#include "TheatreException.hpp"

#include <utility>

Troupe::Troupe(std::string name, int max_size)
    : name_(std::move(name)), max_size_(max_size) {
    if (name_.empty()) {
        throw TheatreException("Название труппы не может быть пустым");
    }
    if (max_size_ <= 0) {
        throw TheatreException("Размер труппы должен быть положительным");
    }
}

void Troupe::add_actor(const std::shared_ptr<Actor>& actor) {
    if (!actor) {
        throw TheatreException("Актёр не может быть пустым");
    }
    if (is_full()) {
        throw TheatreException("В труппе нет свободных мест");
    }
    if (has_actor(actor->get_employee_id())) {
        throw TheatreException("Актёр уже состоит в труппе");
    }
    actors_.push_back(actor);
}

void Troupe::remove_actor(int employee_id) {
    for (auto iterator = actors_.begin(); iterator != actors_.end(); ++iterator) {
        if ((*iterator)->get_employee_id() == employee_id) {
            actors_.erase(iterator);
            return;
        }
    }
    throw TheatreException("Актёр не найден в труппе");
}

bool Troupe::has_actor(int employee_id) const {
    for (const auto& actor : actors_) {
        if (actor->get_employee_id() == employee_id) {
            return true;
        }
    }
    return false;
}

void Troupe::set_director(const std::shared_ptr<Director>& director) {
    if (!director) {
        throw TheatreException("Режиссёр не может быть пустым");
    }
    director_ = director;
}

std::shared_ptr<Actor> Troupe::find_actor_for_role(const std::string& role_name,
                                                   int min_height_cm) const {
    for (const auto& actor : actors_) {
        if (actor->can_play_role(role_name, min_height_cm)) {
            return actor;
        }
    }
    throw ActorUnavailableException("Нет свободного актёра подходящего роста");
}

bool Troupe::is_full() const {
    return static_cast<int>(actors_.size()) >= max_size_;
}

int Troupe::get_actor_count() const {
    return static_cast<int>(actors_.size());
}

const std::string& Troupe::get_name() const {
    return name_;
}

int Troupe::get_max_size() const {
    return max_size_;
}

std::shared_ptr<Director> Troupe::get_director() const {
    return director_;
}

const std::vector<std::shared_ptr<Actor>>& Troupe::get_actors() const {
    return actors_;
}
