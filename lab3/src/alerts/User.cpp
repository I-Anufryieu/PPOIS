#include "User.hpp"

#include "WeatherExceptions.hpp"

#include <utility>

namespace {

bool is_valid_email(const std::string& email) {
    const std::size_t at = email.find('@');
    if (at == std::string::npos || at == 0 || at + 1 >= email.size()) {
        return false;
    }
    const std::size_t dot = email.find('.', at + 1);
    return dot != std::string::npos && dot + 1 < email.size();
}

}

User::User(std::string id, std::string name, std::string email,
           std::string phone, Timestamp created_at, bool is_active)
    : id_(std::move(id)), name_(std::move(name)), email_(std::move(email)),
      phone_(std::move(phone)), created_at_(created_at), is_active_(is_active) {
    if (id_.empty()) {
        throw InvalidAlertException("Идентификатор пользователя не может быть пустым");
    }
    if (name_.empty()) {
        throw InvalidAlertException("Имя пользователя не может быть пустым");
    }
    if (!is_valid_email(email_)) {
        throw InvalidAlertException("Адрес электронной почты пользователя некорректен");
    }
}

std::string User::describe() const {
    std::string text = name_ + " <" + email_ + "> (" + id_ + ")";
    if (!phone_.empty()) {
        text += ", phone " + phone_;
    }
    if (!is_active_) {
        text += " (inactive)";
    }
    return text;
}

const std::string& User::id() const {
    return id_;
}

const std::string& User::name() const {
    return name_;
}

const std::string& User::email() const {
    return email_;
}

const std::string& User::phone() const {
    return phone_;
}

Timestamp User::created_at() const {
    return created_at_;
}

bool User::is_active() const {
    return is_active_;
}
