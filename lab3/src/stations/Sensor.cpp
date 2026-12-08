#include "Sensor.hpp"

#include "Constants.hpp"
#include "SensorReading.hpp"
#include "WeatherExceptions.hpp"

#include <cmath>
#include <utility>

Sensor::Sensor(std::string id, SensorType type, std::string unit,
               double min_value, double max_value, std::string manufacturer,
               Timestamp installed_at, Timestamp last_calibrated_at)
    : id_(std::move(id)), type_(type), status_(SensorStatus::Active),
      unit_(std::move(unit)), min_value_(min_value), max_value_(max_value),
      calibration_offset_(DEFAULT_CALIBRATION_OFFSET),
      manufacturer_(std::move(manufacturer)), installed_at_(installed_at),
      last_calibrated_at_(last_calibrated_at) {
    if (id_.empty()) {
        throw InvalidStationException("Идентификатор датчика не может быть пустым");
    }
    if (unit_.empty()) {
        throw InvalidStationException("Единица измерения датчика не может быть пустой");
    }
    if (!std::isfinite(min_value_) || !std::isfinite(max_value_) ||
        min_value_ >= max_value_) {
        throw InvalidMeasurementException("Диапазон датчика задан неверно");
    }
}

bool Sensor::is_active() const {
    return status_ == SensorStatus::Active;
}

bool Sensor::can_measure(double value) const {
    return std::isfinite(value) && value >= min_value_ && value <= max_value_;
}

void Sensor::set_status(SensorStatus status) {
    status_ = status;
}

void Sensor::calibrate(double offset, Timestamp calibrated_at) {
    if (!std::isfinite(offset) || std::abs(offset) > MAX_CALIBRATION_OFFSET) {
        throw InvalidMeasurementException("Калибровочная поправка вне допустимого диапазона");
    }
    calibration_offset_ = offset;
    if (calibrated_at != Timestamp{}) {
        last_calibrated_at_ = calibrated_at;
    }
}

double Sensor::apply_calibration(double raw_value) const {
    return raw_value + calibration_offset_;
}

SensorReading Sensor::measure(double raw_value, Timestamp taken_at) const {
    if (!is_active()) {
        throw SensorUnavailableException("Датчик " + id_ + " недоступен");
    }
    if (!can_measure(raw_value)) {
        throw InvalidMeasurementException("Показание датчика вне допустимого диапазона");
    }

    const double calibrated = apply_calibration(raw_value);
    const ReadingQuality quality = can_measure(calibrated) ? ReadingQuality::Good
                                                           : ReadingQuality::Suspect;
    return SensorReading(id_, type_, calibrated, unit_, taken_at, quality);
}

std::string Sensor::describe() const {
    std::string text = id_ + " (" + to_string(type_) + ", " + unit_ + ")";
    if (!manufacturer_.empty()) {
        text += " by " + manufacturer_;
    }
    return text;
}

const std::string& Sensor::id() const {
    return id_;
}

SensorType Sensor::type() const {
    return type_;
}

SensorStatus Sensor::status() const {
    return status_;
}

const std::string& Sensor::unit() const {
    return unit_;
}

double Sensor::min_value() const {
    return min_value_;
}

double Sensor::max_value() const {
    return max_value_;
}

double Sensor::calibration_offset() const {
    return calibration_offset_;
}

const std::string& Sensor::manufacturer() const {
    return manufacturer_;
}

Timestamp Sensor::installed_at() const {
    return installed_at_;
}

Timestamp Sensor::last_calibrated_at() const {
    return last_calibrated_at_;
}
