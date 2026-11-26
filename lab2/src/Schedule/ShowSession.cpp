#include "ShowSession.hpp"

#include "Constants.hpp"
#include "SeatAlreadySoldException.hpp"
#include "TheatreException.hpp"

#include <utility>

ShowSession::ShowSession(std::string performance_title, int day, int start_hour, int capacity)
    : performance_title_(std::move(performance_title)),
      day_(day),
      start_hour_(start_hour),
      capacity_(capacity) {
    if (performance_title_.empty()) {
        throw TheatreException("Название спектакля не может быть пустым");
    }
    if (day_ <= 0) {
        throw TheatreException("День сеанса должен быть положительным");
    }
    if (start_hour_ < theatre::MIN_START_HOUR || start_hour_ > theatre::MAX_START_HOUR) {
        throw TheatreException("Час начала сеанса вне допустимого диапазона");
    }
    if (capacity_ <= 0) {
        throw TheatreException("Вместимость сеанса должна быть положительной");
    }
}

void ShowSession::start() {
    if (is_started_) {
        throw TheatreException("Сеанс уже начался");
    }
    is_started_ = true;
}

void ShowSession::finish() {
    if (!is_started_) {
        throw TheatreException("Сеанс ещё не начался");
    }
    is_started_ = false;
}

void ShowSession::sell_ticket() {
    if (is_started_) {
        throw TheatreException("Нельзя продать билет на начавшийся сеанс");
    }
    if (is_sold_out()) {
        throw SeatAlreadySoldException("Все билеты на сеанс проданы");
    }
    ++sold_tickets_;
}

bool ShowSession::is_sold_out() const {
    return sold_tickets_ >= capacity_;
}

const std::string& ShowSession::get_performance_title() const {
    return performance_title_;
}

int ShowSession::get_day() const {
    return day_;
}

int ShowSession::get_start_hour() const {
    return start_hour_;
}

int ShowSession::get_sold_tickets() const {
    return sold_tickets_;
}

int ShowSession::get_capacity() const {
    return capacity_;
}

bool ShowSession::is_started() const {
    return is_started_;
}
