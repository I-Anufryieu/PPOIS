#include "Person.hpp"

#include "Constants.hpp"
#include "TheatreException.hpp"

#include <utility>

Person::Person(std::string full_name, int birth_year, std::string phone, std::string email)
    : full_name_(std::move(full_name)),
      birth_year_(birth_year),
      phone_(std::move(phone)),
      email_(std::move(email)) {
    if (full_name_.empty()) {
        throw TheatreException("Имя человека не может быть пустым");
    }
    if (birth_year_ < theatre::MIN_BIRTH_YEAR) {
        throw TheatreException("Год рождения вне допустимого диапазона");
    }
    if (phone_.empty()) {
        throw TheatreException("Номер телефона не может быть пустым");
    }
    if (email_.find('@') == std::string::npos) {
        throw TheatreException("Некорректный адрес электронной почты");
    }
}

int Person::calculate_age(int current_year) const {
    if (current_year < birth_year_) {
        throw TheatreException("Текущий год не может быть раньше года рождения");
    }
    return current_year - birth_year_;
}

bool Person::is_adult(int current_year) const {
    return calculate_age(current_year) >= theatre::ADULT_AGE;
}

void Person::change_phone(const std::string& new_phone) {
    if (new_phone.empty()) {
        throw TheatreException("Номер телефона не может быть пустым");
    }
    phone_ = new_phone;
}

void Person::change_email(const std::string& new_email) {
    if (new_email.find('@') == std::string::npos) {
        throw TheatreException("Некорректный адрес электронной почты");
    }
    email_ = new_email;
}

const std::string& Person::get_full_name() const {
    return full_name_;
}

int Person::get_birth_year() const {
    return birth_year_;
}

const std::string& Person::get_phone() const {
    return phone_;
}

const std::string& Person::get_email() const {
    return email_;
}
