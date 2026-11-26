#include "Performance.hpp"

#include "Constants.hpp"
#include "TheatreException.hpp"

#include <utility>

Performance::Performance(std::string title, const Play& play, const Cast& cast,
                         const Director& director, bool is_premiere)
    : title_(std::move(title)),
      play_(play),
      cast_(cast),
      director_(director),
      is_premiere_(is_premiere) {
    if (title_.empty()) {
        throw TheatreException("Название спектакля не может быть пустым");
    }
}

void Performance::schedule(int day, int hour) {
    if (is_cancelled_) {
        throw TheatreException("Нельзя назначить отменённый спектакль");
    }
    if (day <= 0) {
        throw TheatreException("День показа должен быть положительным");
    }
    if (hour < theatre::MIN_START_HOUR || hour > theatre::MAX_START_HOUR) {
        throw TheatreException("Час начала вне допустимого диапазона");
    }
    if (!cast_.is_complete()) {
        throw TheatreException("Состав спектакля не готов");
    }
    scheduled_day_ = day;
    scheduled_hour_ = hour;
}

void Performance::cancel() {
    if (is_cancelled_) {
        throw TheatreException("Спектакль уже отменён");
    }
    is_cancelled_ = true;
    scheduled_day_ = 0;
    scheduled_hour_ = 0;
}

bool Performance::is_ready() const {
    return cast_.is_complete() && !is_cancelled_;
}

int Performance::total_duration() const {
    return play_.total_duration();
}

const std::string& Performance::get_title() const {
    return title_;
}

const Play& Performance::get_play() const {
    return play_;
}

const Cast& Performance::get_cast() const {
    return cast_;
}

const Director& Performance::get_director() const {
    return director_;
}

bool Performance::is_premiere() const {
    return is_premiere_;
}

bool Performance::is_scheduled() const {
    return scheduled_day_ > 0;
}

int Performance::get_scheduled_day() const {
    return scheduled_day_;
}

int Performance::get_scheduled_hour() const {
    return scheduled_hour_;
}

bool Performance::is_cancelled() const {
    return is_cancelled_;
}
