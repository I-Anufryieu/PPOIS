#include "WeatherStation.hpp"

#include "WeatherExceptions.hpp"

#include <utility>

WeatherStation::WeatherStation(std::string id, std::string name,
                               GeoLocation location, Timestamp installed_at,
                               std::string description)
    : id_(std::move(id)), name_(std::move(name)), location_(std::move(location)),
      status_(StationStatus::Active), installed_at_(installed_at),
      description_(std::move(description)) {
    if (id_.empty()) {
        throw InvalidStationException("Идентификатор станции не может быть пустым");
    }
    if (name_.empty()) {
        throw InvalidStationException("Название станции не может быть пустым");
    }
}

bool WeatherStation::is_operational() const {
    return status_ == StationStatus::Active;
}

void WeatherStation::set_status(StationStatus status) {
    status_ = status;
}

bool WeatherStation::add_sensor(const Sensor& sensor) {
    for (const auto& existing : sensors_) {
        if (existing.id() == sensor.id()) {
            return false;
        }
    }
    sensors_.push_back(sensor);
    return true;
}

bool WeatherStation::has_sensor(SensorType type) const {
    for (const auto& entry : sensors_) {
        if (entry.type() == type) {
            return true;
        }
    }
    return false;
}

const Sensor& WeatherStation::sensor(const std::string& sensor_id) const {
    for (const auto& entry : sensors_) {
        if (entry.id() == sensor_id) {
            return entry;
        }
    }
    throw SensorUnavailableException("Датчик " + sensor_id + " не найден на станции " + id_);
}

SensorReading WeatherStation::record(const std::string& sensor_id, double raw_value,
                                     Timestamp taken_at) {
    if (!is_operational()) {
        throw SensorUnavailableException("Станция " + id_ + " не принимает наблюдения");
    }
    const SensorReading reading = sensor(sensor_id).measure(raw_value, taken_at);
    readings_.push_back(reading);
    return reading;
}

const SensorReading& WeatherStation::latest_reading(SensorType type) const {
    for (auto it = readings_.rbegin(); it != readings_.rend(); ++it) {
        if (it->type() == type) {
            return *it;
        }
    }
    throw SensorUnavailableException("Нет наблюдений типа " + to_string(type));
}

double WeatherStation::average_reading(SensorType type) const {
    double sum = 0.0;
    std::size_t count = 0;
    for (const auto& reading : readings_) {
        if (reading.type() == type && reading.is_usable()) {
            sum += reading.value();
            ++count;
        }
    }
    if (count == 0) {
        throw SensorUnavailableException("Нет достоверных наблюдений типа " + to_string(type));
    }
    return sum / static_cast<double>(count);
}

std::string WeatherStation::describe() const {
    std::string text = name_ + " [" + id_ + "], " + location_.name() + ", " +
                       to_string(status_);
    if (!description_.empty()) {
        text += " (" + description_ + ")";
    }
    return text;
}

const std::string& WeatherStation::id() const {
    return id_;
}

const std::string& WeatherStation::name() const {
    return name_;
}

const GeoLocation& WeatherStation::location() const {
    return location_;
}

StationStatus WeatherStation::status() const {
    return status_;
}

const std::vector<Sensor>& WeatherStation::sensors() const {
    return sensors_;
}

const std::vector<SensorReading>& WeatherStation::readings() const {
    return readings_;
}

std::size_t WeatherStation::sensor_count() const {
    return sensors_.size();
}

std::size_t WeatherStation::reading_count() const {
    return readings_.size();
}

Timestamp WeatherStation::installed_at() const {
    return installed_at_;
}

const std::string& WeatherStation::description() const {
    return description_;
}
