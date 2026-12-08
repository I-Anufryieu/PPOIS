#include "StationNetwork.hpp"

#include "WeatherExceptions.hpp"

#include <cmath>
#include <limits>
#include <utility>

StationNetwork::StationNetwork(std::string name)
    : name_(std::move(name)) {
    if (name_.empty()) {
        throw InvalidStationException("Название сети станций не может быть пустым");
    }
}

void StationNetwork::add_station(const WeatherStation& station) {
    if (contains(station.id())) {
        throw DuplicateStationException("Станция уже зарегистрирована: " + station.id());
    }
    stations_.push_back(station);
}

bool StationNetwork::remove_station(const std::string& station_id) {
    for (auto it = stations_.begin(); it != stations_.end(); ++it) {
        if (it->id() == station_id) {
            stations_.erase(it);
            return true;
        }
    }
    return false;
}

bool StationNetwork::contains(const std::string& station_id) const {
    return find(station_id) != nullptr;
}

const WeatherStation* StationNetwork::find(const std::string& station_id) const {
    for (const auto& station : stations_) {
        if (station.id() == station_id) {
            return &station;
        }
    }
    return nullptr;
}

WeatherStation* StationNetwork::find(const std::string& station_id) {
    for (auto& station : stations_) {
        if (station.id() == station_id) {
            return &station;
        }
    }
    return nullptr;
}

const WeatherStation* StationNetwork::nearest_station(const Coordinates& point) const {
    const WeatherStation* nearest = nullptr;
    double best_distance = std::numeric_limits<double>::max();

    for (const auto& station : stations_) {
        if (!station.is_operational()) {
            continue;
        }
        const double distance = station.location().coordinates().distance_to(point);
        if (distance < best_distance) {
            best_distance = distance;
            nearest = &station;
        }
    }
    return nearest;
}

std::vector<const WeatherStation*> StationNetwork::stations_within(
    const Coordinates& point, double radius_km) const {
    if (!std::isfinite(radius_km) || radius_km <= 0.0) {
        throw InvalidMeasurementException("Радиус поиска станций должен быть положительным");
    }

    std::vector<const WeatherStation*> result;
    for (const auto& station : stations_) {
        if (!station.is_operational()) {
            continue;
        }
        if (station.location().coordinates().is_within_radius(point, radius_km)) {
            result.push_back(&station);
        }
    }
    return result;
}

std::size_t StationNetwork::station_count() const {
    return stations_.size();
}

std::size_t StationNetwork::active_count() const {
    std::size_t count = 0;
    for (const auto& station : stations_) {
        if (station.is_operational()) {
            ++count;
        }
    }
    return count;
}

std::string StationNetwork::summary() const {
    return name_ + ": " + std::to_string(station_count()) + " stations, " +
           std::to_string(active_count()) + " active";
}

const std::string& StationNetwork::name() const {
    return name_;
}

const std::vector<WeatherStation>& StationNetwork::stations() const {
    return stations_;
}
