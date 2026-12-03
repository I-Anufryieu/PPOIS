#pragma once

#include "Enums.hpp"
#include "Types.hpp"

#include <string>

class SensorReading;

class Sensor {
public:
    Sensor(std::string id, SensorType type, std::string unit,
           double min_value, double max_value);

    bool is_active() const;
    bool can_measure(double value) const;
    void set_status(SensorStatus status);
    void calibrate(double offset);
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

private:
    std::string id_;
    SensorType type_;
    SensorStatus status_;
    std::string unit_;
    double min_value_;
    double max_value_;
    double calibration_offset_;
};
