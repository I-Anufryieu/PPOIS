#include "MakeupArtist.hpp"

#include "TheatreException.hpp"

#include <utility>

MakeupArtist::MakeupArtist(int employee_id, std::string full_name, int birth_year,
                           std::string phone, std::string email, double salary, int hire_year,
                           std::string specialization, int completed_makeups)
    : Employee(employee_id, std::move(full_name), birth_year, std::move(phone),
               std::move(email), "Гримёр", salary, hire_year),
      specialization_(std::move(specialization)),
      completed_makeups_(completed_makeups) {
    if (specialization_.empty()) {
        throw TheatreException("Специализация гримёра не может быть пустой");
    }
    if (completed_makeups_ < 0) {
        throw TheatreException("Количество гримов не может быть отрицательным");
    }
}

bool MakeupArtist::can_makeup(const std::string& specialization) const {
    if (specialization.empty()) {
        throw TheatreException("Специализация не может быть пустой");
    }
    return specialization_ == specialization;
}

void MakeupArtist::start_makeup(const std::string& actor_name) {
    if (actor_name.empty()) {
        throw TheatreException("Имя актёра не может быть пустым");
    }
    if (!is_available_) {
        throw TheatreException("Гримёр уже занят другим актёром");
    }
    is_available_ = false;
    current_actor_ = actor_name;
}

void MakeupArtist::finish_makeup() {
    if (is_available_) {
        throw TheatreException("Гримёр не занят ни одним актёром");
    }
    is_available_ = true;
    current_actor_.clear();
    ++completed_makeups_;
}

void MakeupArtist::change_specialization(const std::string& new_specialization) {
    if (new_specialization.empty()) {
        throw TheatreException("Специализация не может быть пустой");
    }
    specialization_ = new_specialization;
}

const std::string& MakeupArtist::get_specialization() const {
    return specialization_;
}

int MakeupArtist::get_completed_makeups() const {
    return completed_makeups_;
}

bool MakeupArtist::is_available() const {
    return is_available_;
}

const std::string& MakeupArtist::get_current_actor() const {
    return current_actor_;
}
