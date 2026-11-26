#include "Play.hpp"

#include "TheatreException.hpp"

#include <utility>

Play::Play(std::string title, std::string author, const Genre& genre)
    : title_(std::move(title)), author_(std::move(author)), genre_(genre) {
    if (title_.empty()) {
        throw TheatreException("Название пьесы не может быть пустым");
    }
    if (author_.empty()) {
        throw TheatreException("Автор пьесы не может быть пустым");
    }
}

void Play::add_act(Act act) {
    int act_number = act.get_number();
    for (const auto& existing : acts_) {
        if (existing.get_number() == act_number) {
            throw TheatreException("Действие с таким номером уже добавлено");
        }
    }
    acts_.push_back(std::move(act));
}

int Play::count_scenes() const {
    int scene_count = 0;
    for (const auto& act : acts_) {
        scene_count += static_cast<int>(act.get_scenes().size());
    }
    return scene_count;
}

int Play::total_duration() const {
    int duration = 0;
    for (const auto& act : acts_) {
        duration += act.total_duration();
    }
    return duration;
}

Act& Play::find_act(int number) {
    for (auto& act : acts_) {
        if (act.get_number() == number) {
            return act;
        }
    }
    throw TheatreException("Действие с таким номером не найдено");
}

const std::string& Play::get_title() const {
    return title_;
}

const std::string& Play::get_author() const {
    return author_;
}

const Genre& Play::get_genre() const {
    return genre_;
}

const std::vector<Act>& Play::get_acts() const {
    return acts_;
}
