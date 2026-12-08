#pragma once

#include "Constants.hpp"
#include "Enums.hpp"
#include "Types.hpp"

#include <string>

class SensorReading {
public:
    SensorReading(std::string sensor_id, SensorType type, double value,
                  std::string unit, Timestamp taken_at,
                  ReadingQuality quality = ReadingQuality::Good);

    bool is_usable() const;
    bool is_fresh(Timestamp now,
                  int max_age_minutes = MAX_READING_AGE_MINUTES) const;
    double age_minutes(Timestamp now) const;
    std::string describe() const;

    const std::string& sensor_id() const;
    SensorType type() const;
    double value() const;
    const std::string& unit() const;
    Timestamp taken_at() const;
    ReadingQuality quality() const;

private:
    std::string sensor_id_;
    SensorType type_;
    double value_;
    std::string unit_;
    Timestamp taken_at_;
    ReadingQuality quality_;
};
