#pragma once

#include <string>

class ShowSession {
public:
    ShowSession(std::string performance_title, int day, int start_hour, int capacity);
    ~ShowSession() = default;

    void start();
    void finish();
    void sell_ticket();
    bool is_sold_out() const;

    const std::string& get_performance_title() const;
    int get_day() const;
    int get_start_hour() const;
    int get_sold_tickets() const;
    int get_capacity() const;
    bool is_started() const;

private:
    std::string performance_title_;
    int day_;
    int start_hour_;
    int sold_tickets_ = 0;
    int capacity_;
    bool is_started_ = false;
};
