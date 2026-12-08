#include "SensorReading.hpp"

#include "WeatherExceptions.hpp"

#include <chrono>
#include <cmath>
#include <iomanip>
#include <sstream>
#include <utility>

SensorReading::SensorReading(std::string sensor_id, SensorType type, double value,
                             std::string unit, Timestamp taken_at, ReadingQuality quality)
    : sensor_id_(std::move(sensor_id)), type_(type), value_(value),
      unit_(std::move(unit)), taken_at_(taken_at), quality_(quality) {
    if (sensor_id_.empty()) {
        throw InvalidStationException("Идентификатор датчика наблюдения не может быть пустым");
    }
    if (unit_.empty()) {
        throw InvalidMeasurementException("Единица измерения наблюдения не может быть пустой");
    }
    if (!std::isfinite(value_)) {
        throw InvalidMeasurementException("Значение наблюдения должно быть числом");
    }
}

bool SensorReading::is_usable() const {
    return quality_ == ReadingQuality::Good;
}

bool SensorReading::is_fresh(Timestamp now, int max_age_minutes) const {
    if (max_age_minutes < 0) {
        throw InvalidMeasurementException(
            "Максимальный возраст наблюдения не может быть отрицательным");
    }
    if (now < taken_at_) {
        return false;
    }
    return age_minutes(now) <= max_age_minutes;
}

double SensorReading::age_minutes(Timestamp now) const {
    if (now < taken_at_) {
        throw InvalidMeasurementException("Время наблюдения не может быть в будущем");
    }
    const auto seconds = std::chrono::duration_cast<std::chrono::seconds>(now - taken_at_);
    return static_cast<double>(seconds.count()) / SECONDS_PER_MINUTE;
}

std::string SensorReading::describe() const {
    std::ostringstream stream;
    stream << to_string(type_) << " " << std::fixed << std::setprecision(1) << value_
           << " " << unit_ << " (" << to_string(quality_) << ")";
    return stream.str();
}

const std::string& SensorReading::sensor_id() const {
    return sensor_id_;
}

SensorType SensorReading::type() const {
    return type_;
}

double SensorReading::value() const {
    return value_;
}

const std::string& SensorReading::unit() const {
    return unit_;
}

Timestamp SensorReading::taken_at() const {
    return taken_at_;
}

ReadingQuality SensorReading::quality() const {
    return quality_;
}
