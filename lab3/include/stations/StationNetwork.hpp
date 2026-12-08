#pragma once

#include "Constants.hpp"
#include "Coordinates.hpp"
#include "WeatherStation.hpp"

#include <cstddef>
#include <string>
#include <vector>

class StationNetwork {
public:
    explicit StationNetwork(std::string name);

    void add_station(const WeatherStation& station);
    bool remove_station(const std::string& station_id);
    bool contains(const std::string& station_id) const;
    WeatherStation* find(const std::string& station_id);
    const WeatherStation* find(const std::string& station_id) const;
    const WeatherStation* nearest_station(const Coordinates& point) const;
    std::vector<const WeatherStation*> stations_within(
        const Coordinates& point,
        double radius_km = NEARBY_STATION_RADIUS_KM) const;
    std::size_t station_count() const;
    std::size_t active_count() const;
    std::string summary() const;

    const std::string& name() const;
    const std::vector<WeatherStation>& stations() const;

private:
    std::string name_;
    std::vector<WeatherStation> stations_;
};
