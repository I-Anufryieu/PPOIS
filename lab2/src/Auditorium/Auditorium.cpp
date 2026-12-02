#include "Auditorium.hpp"

#include "TheatreException.hpp"

#include <utility>

Auditorium::Auditorium(std::string name, std::shared_ptr<Stage> stage)
    : name_(std::move(name)), stage_(std::move(stage)) {
    if (name_.empty()) {
        throw TheatreException("Название зала не может быть пустым");
    }
    if (!stage_) {
        throw TheatreException("Сцена зала не может быть пустой");
    }
}

void Auditorium::add_zone(std::shared_ptr<AuditoriumZone> zone) {
    if (!zone) {
        throw TheatreException("Зона зала не может быть пустой");
    }
    const std::string& zone_name = zone->get_name();
    for (const auto& existing : zones_) {
        if (existing->get_name() == zone_name) {
            throw TheatreException("Зона с таким названием уже добавлена");
        }
    }
    zones_.push_back(std::move(zone));
}

std::shared_ptr<AuditoriumZone> Auditorium::find_zone(const std::string& name) const {
    for (const auto& zone : zones_) {
        if (zone->get_name() == name) {
            return zone;
        }
    }
    throw TheatreException("Зона с таким названием не найдена");
}

int Auditorium::total_capacity() const {
    int capacity = 0;
    for (const auto& zone : zones_) {
        capacity += zone->get_capacity();
    }
    return capacity;
}

int Auditorium::count_available_seats() const {
    int available_seats = 0;
    for (const auto& zone : zones_) {
        available_seats += zone->count_available_seats();
    }
    return available_seats;
}

void Auditorium::reserve_seat(const std::string& zone_name, int row_number, int seat_number) {
    std::shared_ptr<AuditoriumZone> zone = find_zone(zone_name);
    zone->reserve_seat(row_number, seat_number);
}

bool Auditorium::is_sold_out() const {
    if (total_capacity() == 0) {
        return false;
    }
    return count_available_seats() == 0;
}

const std::string& Auditorium::get_name() const {
    return name_;
}

const std::vector<std::shared_ptr<AuditoriumZone>>& Auditorium::get_zones() const {
    return zones_;
}

const std::shared_ptr<Stage>& Auditorium::get_stage() const {
    return stage_;
}
