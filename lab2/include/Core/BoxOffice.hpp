#pragma once

#include "TicketOffice.hpp"

#include <memory>
#include <string>
#include <vector>

class BoxOffice {
public:
    explicit BoxOffice(std::string hall_name);
    ~BoxOffice() = default;

    void add_counter(const std::shared_ptr<TicketOffice>& counter);
    void open();
    void close();
    void open_all_counters();
    void close_all_counters();
    int count_open_counters() const;

    const std::string& get_hall_name() const;
    const std::vector<std::shared_ptr<TicketOffice>>& get_counters() const;
    bool is_open() const;

private:
    std::string hall_name_;
    std::vector<std::shared_ptr<TicketOffice>> counters_;
    bool is_open_ = false;
};