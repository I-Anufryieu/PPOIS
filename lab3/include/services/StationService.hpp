#pragma once

#include "Constants.hpp"
#include "Coordinates.hpp"
#include "Enums.hpp"
#include "Sensor.hpp"
#include "SensorReading.hpp"
#include "StationNetwork.hpp"
#include "WeatherStation.hpp"

#include <cstddef>
#include <string>
#include <vector>

class StationService {
public:
    StationService();
    explicit StationService(StationNetwork network);

    void register_station(const WeatherStation& station);
    bool remove_station(const std::string& station_id);
    bool add_sensor(const std::string& station_id, const Sensor& sensor);
    SensorReading record(const std::string& station_id,
                         const std::string& sensor_id, double raw_value,
                         Timestamp taken_at);

    const WeatherStation* find(const std::string& station_id) const;
    const WeatherStation* nearest(const Coordinates& point) const;
    std::vector<const WeatherStation*> within(
        const Coordinates& point,
        double radius_km = NEARBY_STATION_RADIUS_KM) const;

    const SensorReading& latest_reading(const std::string& station_id,
                                        SensorType type) const;
    double average_reading(const std::string& station_id,
                           SensorType type) const;
    std::vector<SensorReading> latest_readings(SensorType type) const;
    double network_average(SensorType type) const;

    std::size_t station_count() const;
    std::size_t active_count() const;
    std::string summary() const;

    const StationNetwork& network() const;

private:
    const WeatherStation& require_station(const std::string& station_id) const;

    StationNetwork network_;
};
