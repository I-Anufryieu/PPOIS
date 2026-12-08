#pragma once

#include "Coordinates.hpp"
#include "GeoLocation.hpp"
#include "Sensor.hpp"
#include "TimeZone.hpp"
#include "Types.hpp"
#include "WeatherStation.hpp"

#include <chrono>
#include <string>

inline Timestamp at_minutes(int minutes) {
    return Timestamp{} + std::chrono::minutes(minutes);
}

inline GeoLocation make_location(const std::string& name, double latitude,
                                 double longitude) {
    return GeoLocation(name, Coordinates(latitude, longitude, 0.0),
                       TimeZone("UTC", 0), "BY", "Minsk");
}

inline Sensor make_temperature_sensor() {
    return Sensor("temp-1", SensorType::Temperature, "C", -50.0, 60.0);
}

inline WeatherStation make_station(const std::string& id, const std::string& name,
                                   double latitude, double longitude) {
    return WeatherStation(id, name, make_location(name, latitude, longitude));
}
