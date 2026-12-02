#include "SoundEngineer.hpp"

#include "Constants.hpp"
#include "TheatreException.hpp"

#include <utility>

SoundEngineer::SoundEngineer(int employee_id, std::string full_name, int birth_year,
                             std::string phone, std::string email, double salary, int hire_year,
                             int certification_level)
    : Employee(employee_id, std::move(full_name), birth_year, std::move(phone),
               std::move(email), "Звукорежиссёр", salary, hire_year),
      certification_level_(certification_level) {
    if (certification_level_ < theatre::MIN_CERTIFICATION_LEVEL ||
        certification_level_ > theatre::MAX_CERTIFICATION_LEVEL) {
        throw TheatreException("Уровень сертификации вне допустимого диапазона");
    }
}

bool SoundEngineer::can_handle(int required_level) const {
    if (required_level <= 0) {
        throw TheatreException("Требуемый уровень должен быть положительным");
    }
    return certification_level_ >= required_level;
}

void SoundEngineer::upgrade_certification() {
    if (certification_level_ >= theatre::MAX_CERTIFICATION_LEVEL) {
        throw TheatreException("Максимальный уровень сертификации уже достигнут");
    }
    ++certification_level_;
}

void SoundEngineer::start_session(const std::string& performance_title) {
    if (performance_title.empty()) {
        throw TheatreException("Название спектакля не может быть пустым");
    }
    if (!is_available_) {
        throw TheatreException("Звукорежиссёр уже занят сеансом");
    }
    is_available_ = false;
    current_session_ = performance_title;
}

void SoundEngineer::finish_session() {
    if (is_available_) {
        throw TheatreException("Звукорежиссёр не занят сеансом");
    }
    is_available_ = true;
    current_session_.clear();
}

int SoundEngineer::get_certification_level() const {
    return certification_level_;
}

bool SoundEngineer::is_available() const {
    return is_available_;
}

const std::string& SoundEngineer::get_current_session() const {
    return current_session_;
}
