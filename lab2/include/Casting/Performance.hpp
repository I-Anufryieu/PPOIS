#pragma once

#include "Cast.hpp"
#include "Director.hpp"
#include "Play.hpp"

#include <string>

class Performance {
public:
    Performance(std::string title, const Play& play, const Cast& cast, const Director& director,
                bool is_premiere);
    ~Performance() = default;

    void schedule(int day, int hour);
    void cancel();
    bool is_ready() const;
    int total_duration() const;

    const std::string& get_title() const;
    const Play& get_play() const;
    const Cast& get_cast() const;
    const Director& get_director() const;
    bool is_premiere() const;
    bool is_scheduled() const;
    int get_scheduled_day() const;
    int get_scheduled_hour() const;
    bool is_cancelled() const;

private:
    std::string title_;
    Play play_;
    Cast cast_;
    Director director_;
    bool is_premiere_;
    int scheduled_day_ = 0;
    int scheduled_hour_ = 0;
    bool is_cancelled_ = false;
};
