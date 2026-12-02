#pragma once

#include "AuditoriumZone.hpp"
#include "Stage.hpp"

#include <memory>
#include <string>
#include <vector>

class Auditorium {
public:
    Auditorium(std::string name, std::shared_ptr<Stage> stage);
    ~Auditorium() = default;

    void add_zone(std::shared_ptr<AuditoriumZone> zone);
    std::shared_ptr<AuditoriumZone> find_zone(const std::string& name) const;
    int total_capacity() const;
    int count_available_seats() const;
    void reserve_seat(const std::string& zone_name, int row_number, int seat_number);
    bool is_sold_out() const;

    const std::string& get_name() const;
    const std::vector<std::shared_ptr<AuditoriumZone>>& get_zones() const;
    const std::shared_ptr<Stage>& get_stage() const;

private:
    std::string name_;
    std::vector<std::shared_ptr<AuditoriumZone>> zones_;
    std::shared_ptr<Stage> stage_;
};
