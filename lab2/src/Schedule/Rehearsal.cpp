#include "Rehearsal.hpp"

#include "Constants.hpp"
#include "TheatreException.hpp"

#include <utility>

Rehearsal::Rehearsal(std::string title, int day, int start_hour, int duration_minutes)
    : title_(std::move(title)),
      day_(day),
      start_hour_(start_hour),
      duration_minutes_(duration_minutes) {
    if (title_.empty()) {
        throw TheatreException("Название репетиции не может быть пустым");
    }
    if (day_ <= 0) {
        throw TheatreException("День репетиции должен быть положительным");
    }
    if (start_hour_ < theatre::MIN_START_HOUR || start_hour_ > theatre::MAX_START_HOUR) {
        throw TheatreException("Час начала репетиции вне допустимого диапазона");
    }
    if (duration_minutes_ <= 0) {
        throw TheatreException("Длительность репетиции должна быть положительной");
    }
}

void Rehearsal::confirm() {
    if (is_confirmed_) {
        throw TheatreException("Репетиция уже подтверждена");
    }
    is_confirmed_ = true;
}

void Rehearsal::cancel() {
    if (!is_confirmed_) {
        throw TheatreException("Репетиция ещё не подтверждена");
    }
    is_confirmed_ = false;
}

bool Rehearsal::overlaps(const Rehearsal& other) const {
    if (day_ != other.day_) {
        return false;
    }
    int start = start_hour_ * theatre::MINUTES_PER_HOUR;
    int end = start + duration_minutes_;
    int other_start = other.start_hour_ * theatre::MINUTES_PER_HOUR;
    int other_end = other_start + other.duration_minutes_;
    return start < other_end && other_start < end;
}

void Rehearsal::reschedule(int day, int hour) {
    if (day <= 0) {
        throw TheatreException("День репетиции должен быть положительным");
    }
    if (hour < theatre::MIN_START_HOUR || hour > theatre::MAX_START_HOUR) {
        throw TheatreException("Час начала репетиции вне допустимого диапазона");
    }
    day_ = day;
    start_hour_ = hour;
}

const std::string& Rehearsal::get_title() const {
    return title_;
}

int Rehearsal::get_day() const {
    return day_;
}

int Rehearsal::get_start_hour() const {
    return start_hour_;
}

int Rehearsal::get_duration_minutes() const {
    return duration_minutes_;
}

bool Rehearsal::is_confirmed() const {
    return is_confirmed_;
}
