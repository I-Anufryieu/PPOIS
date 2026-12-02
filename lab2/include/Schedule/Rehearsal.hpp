#pragma once

#include <string>

class Rehearsal {
public:
    Rehearsal(std::string title, int day, int start_hour, int duration_minutes);
    ~Rehearsal() = default;

    void confirm();
    void cancel();
    bool overlaps(const Rehearsal& other) const;
    void reschedule(int day, int hour);

    const std::string& get_title() const;
    int get_day() const;
    int get_start_hour() const;
    int get_duration_minutes() const;
    bool is_confirmed() const;

private:
    std::string title_;
    int day_;
    int start_hour_;
    int duration_minutes_;
    bool is_confirmed_ = false;
};
