#include "BoxOffice.hpp"

#include "TheatreException.hpp"

#include <utility>

BoxOffice::BoxOffice(std::string hall_name) : hall_name_(std::move(hall_name)) {
    if (hall_name_.empty()) {
        throw TheatreException("Название кассового зала не может быть пустым");
    }
}

void BoxOffice::add_counter(const std::shared_ptr<TicketOffice>& counter) {
    if (!counter) {
        throw TheatreException("Касса не может быть пустым указателем");
    }
    counters_.push_back(counter);
}

void BoxOffice::open() {
    if (is_open_) {
        throw TheatreException("Кассовый зал уже открыт");
    }
    is_open_ = true;
}

void BoxOffice::close() {
    if (!is_open_) {
        throw TheatreException("Кассовый зал уже закрыт");
    }
    is_open_ = false;
}

void BoxOffice::open_all_counters() {
    for (const auto& counter : counters_) {
        if (!counter->is_open()) {
            counter->open();
        }
    }
}

void BoxOffice::close_all_counters() {
    for (const auto& counter : counters_) {
        if (counter->is_open()) {
            counter->close();
        }
    }
}

int BoxOffice::count_open_counters() const {
    int count = 0;
    for (const auto& counter : counters_) {
        if (counter->is_open()) {
            ++count;
        }
    }
    return count;
}

const std::string& BoxOffice::get_hall_name() const {
    return hall_name_;
}

const std::vector<std::shared_ptr<TicketOffice>>& BoxOffice::get_counters() const {
    return counters_;
}

bool BoxOffice::is_open() const {
    return is_open_;
}