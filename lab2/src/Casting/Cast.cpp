#include "Cast.hpp"

#include "ActorUnavailableException.hpp"
#include "Constants.hpp"
#include "TheatreException.hpp"

#include <utility>

namespace {

void validate_role_index(int role_index, int role_count) {
    if (role_index < 0 || role_index >= role_count) {
        throw TheatreException("Неверный индекс роли");
    }
}

}

Cast::Cast(std::string performance_title) : performance_title_(std::move(performance_title)) {
    if (performance_title_.empty()) {
        throw TheatreException("Название спектакля не может быть пустым");
    }
}

void Cast::add_role(Role role) {
    roles_.push_back(std::move(role));
    assigned_actor_ids_.push_back(theatre::UNASSIGNED_ACTOR_ID);
}

void Cast::assign_actor(int role_index, int actor_id) {
    validate_role_index(role_index, static_cast<int>(roles_.size()));
    if (actor_id <= 0) {
        throw TheatreException("Идентификатор актёра должен быть положительным");
    }
    if (assigned_actor_ids_[role_index] != theatre::UNASSIGNED_ACTOR_ID) {
        throw TheatreException("Роль уже занята актёром");
    }
    for (int existing_id : assigned_actor_ids_) {
        if (existing_id == actor_id) {
            throw ActorUnavailableException("Актёр уже занят в этом составе");
        }
    }
    assigned_actor_ids_[role_index] = actor_id;
}

void Cast::unassign_actor(int role_index) {
    validate_role_index(role_index, static_cast<int>(roles_.size()));
    if (assigned_actor_ids_[role_index] == theatre::UNASSIGNED_ACTOR_ID) {
        throw TheatreException("Роль не занята актёром");
    }
    assigned_actor_ids_[role_index] = theatre::UNASSIGNED_ACTOR_ID;
}

int Cast::find_actor(int role_index) const {
    validate_role_index(role_index, static_cast<int>(roles_.size()));
    int actor_id = assigned_actor_ids_[role_index];
    if (actor_id == theatre::UNASSIGNED_ACTOR_ID) {
        throw TheatreException("Роль не занята актёром");
    }
    return actor_id;
}

bool Cast::is_complete() const {
    if (roles_.empty()) {
        return false;
    }
    for (int actor_id : assigned_actor_ids_) {
        if (actor_id == theatre::UNASSIGNED_ACTOR_ID) {
            return false;
        }
    }
    return true;
}

int Cast::count_assigned() const {
    int assigned = 0;
    for (int actor_id : assigned_actor_ids_) {
        if (actor_id != theatre::UNASSIGNED_ACTOR_ID) {
            ++assigned;
        }
    }
    return assigned;
}

const std::string& Cast::get_performance_title() const {
    return performance_title_;
}

const std::vector<Role>& Cast::get_roles() const {
    return roles_;
}

const std::vector<int>& Cast::get_assigned_actor_ids() const {
    return assigned_actor_ids_;
}
