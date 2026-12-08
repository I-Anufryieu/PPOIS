#pragma once

#include "Enums.hpp"
#include "Types.hpp"

#include <string>

class SensorReading;

class Sensor {
public:
    Sensor(std::string id, SensorType type, std::string unit,
           double min_value, double max_value, std::string manufacturer = "",
           Timestamp installed_at = Timestamp{},
           Timestamp last_calibrated_at = Timestamp{});

    bool is_active() const;
    bool can_measure(double value) const;
    void set_status(SensorStatus status);
    void calibrate(double offset, Timestamp calibrated_at = Timestamp{});
    double apply_calibration(double raw_value) const;
    SensorReading measure(double raw_value, Timestamp taken_at) const;
    std::string describe() const;

    const std::string& id() const;
    SensorType type() const;
    SensorStatus status() const;
    const std::string& unit() const;
    double min_value() const;
    double max_value() const;
    double calibration_offset() const;
    const std::string& manufacturer() const;
    Timestamp installed_at() const;
    Timestamp last_calibrated_at() const;

private:
    std::string id_;
    SensorType type_;
    SensorStatus status_;
    std::string unit_;
    double min_value_;
    double max_value_;
    double calibration_offset_;
    std::string manufacturer_;
    Timestamp installed_at_;
    Timestamp last_calibrated_at_;
};
