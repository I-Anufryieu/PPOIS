#include "Alert.hpp"

#include "WeatherExceptions.hpp"

#include <utility>

Alert::Alert(std::string id, AlertLevel level, std::string region,
             std::string title, std::string message, Timestamp issued_at,
             Timestamp expires_at, std::string source_rule_id)
    : id_(std::move(id)), level_(std::move(level)), region_(std::move(region)),
      title_(std::move(title)), message_(std::move(message)),
      issued_at_(issued_at), expires_at_(expires_at),
      source_rule_id_(std::move(source_rule_id)) {
    if (id_.empty()) {
        throw InvalidAlertException("Идентификатор тревоги не может быть пустым");
    }
    if (title_.empty()) {
        throw InvalidAlertException("Заголовок тревоги не может быть пустым");
    }
    if (message_.empty()) {
        throw InvalidAlertException("Сообщение тревоги не может быть пустым");
    }
    if (expires_at_ < issued_at_) {
        throw InvalidAlertException(
            "Время окончания тревоги раньше времени выпуска");
    }
}

bool Alert::is_active(Timestamp now) const {
    return now >= issued_at_ && now <= expires_at_;
}

bool Alert::is_expired(Timestamp now) const {
    return now > expires_at_;
}

bool Alert::is_critical() const {
    return level_.is_critical();
}

std::string Alert::describe() const {
    const std::string scope = region_.empty() ? "all regions" : region_;
    return to_string(level_.severity()) + " [" + scope + "] " + title_ + ": " +
           message_;
}

const std::string& Alert::id() const {
    return id_;
}

const AlertLevel& Alert::level() const {
    return level_;
}

const std::string& Alert::region() const {
    return region_;
}

const std::string& Alert::title() const {
    return title_;
}

const std::string& Alert::message() const {
    return message_;
}

Timestamp Alert::issued_at() const {
    return issued_at_;
}

Timestamp Alert::expires_at() const {
    return expires_at_;
}

const std::string& Alert::source_rule_id() const {
    return source_rule_id_;
}
