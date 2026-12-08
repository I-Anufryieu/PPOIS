#pragma once

#include "Enums.hpp"
#include "GeoLocation.hpp"
#include "Sensor.hpp"
#include "SensorReading.hpp"
#include "Types.hpp"

#include <cstddef>
#include <string>
#include <vector>

class WeatherStation {
public:
    WeatherStation(std::string id, std::string name, GeoLocation location,
                   Timestamp installed_at = Timestamp{},
                   std::string description = "");

    bool is_operational() const;
    void set_status(StationStatus status);
    bool add_sensor(const Sensor& sensor);
    bool has_sensor(SensorType type) const;
    const Sensor& sensor(const std::string& sensor_id) const;
    SensorReading record(const std::string& sensor_id, double raw_value, Timestamp taken_at);
    const SensorReading& latest_reading(SensorType type) const;
    double average_reading(SensorType type) const;
    std::string describe() const;

    const std::string& id() const;
    const std::string& name() const;
    const GeoLocation& location() const;
    StationStatus status() const;
    const std::vector<Sensor>& sensors() const;
    const std::vector<SensorReading>& readings() const;
    std::size_t sensor_count() const;
    std::size_t reading_count() const;
    Timestamp installed_at() const;
    const std::string& description() const;

private:
    std::string id_;
    std::string name_;
    GeoLocation location_;
    StationStatus status_;
    std::vector<Sensor> sensors_;
    std::vector<SensorReading> readings_;
    Timestamp installed_at_;
    std::string description_;
};
