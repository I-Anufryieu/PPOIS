#include "Role.hpp"

#include "TheatreException.hpp"

#include <utility>

Role::Role(std::string name, int min_height_cm, std::string required_voice_type, bool is_lead)
    : name_(std::move(name)),
      min_height_cm_(min_height_cm),
      required_voice_type_(std::move(required_voice_type)),
      is_lead_(is_lead) {
    if (name_.empty()) {
        throw TheatreException("Название роли не может быть пустым");
    }
    if (min_height_cm_ <= 0) {
        throw TheatreException("Минимальный рост должен быть положительным");
    }
    if (required_voice_type_.empty()) {
        throw TheatreException("Требуемый тип голоса не может быть пустым");
    }
}

bool Role::is_suitable_for(const Actor& actor) const {
    bool height_matches = actor.get_height_cm() >= min_height_cm_;
    bool voice_matches = actor.get_voice_type() == required_voice_type_;
    return height_matches && voice_matches;
}

std::string Role::describe() const {
    std::string kind = is_lead_ ? "Главная роль" : "Роль";
    std::string height = std::to_string(min_height_cm_);
    return kind + " «" + name_ + "»: рост от " + height + " см, голос " + required_voice_type_;
}

const std::string& Role::get_name() const {
    return name_;
}

int Role::get_min_height_cm() const {
    return min_height_cm_;
}

const std::string& Role::get_required_voice_type() const {
    return required_voice_type_;
}

bool Role::is_lead() const {
    return is_lead_;
}
