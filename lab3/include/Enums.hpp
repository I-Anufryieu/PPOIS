#pragma once

#include <string>

enum class PrecipitationType {
    None,
    Rain,
    Snow,
    Sleet,
    Hail
};

enum class TrendDirection {
    Rising,
    Falling,
    Stable
};

enum class StationStatus {
    Active,
    Maintenance,
    Offline,
    Decommissioned
};

enum class SensorType {
    Temperature,
    Wind,
    Humidity,
    Pressure,
    Precipitation,
    CloudCover,
    Visibility,
    UvIndex,
    AirQuality
};

enum class SensorStatus {
    Active,
    Calibrating,
    Faulty,
    Retired
};

enum class ReadingQuality {
    Good,
    Suspect,
    Bad
};

enum class ModelRunStatus {
    Pending,
    Running,
    Completed,
    Failed
};

inline std::string to_string(PrecipitationType type) {
    switch (type) {
        case PrecipitationType::None: return "none";
        case PrecipitationType::Rain: return "rain";
        case PrecipitationType::Snow: return "snow";
        case PrecipitationType::Sleet: return "sleet";
        case PrecipitationType::Hail: return "hail";
    }
    return "unknown";
}

inline std::string to_string(TrendDirection direction) {
    switch (direction) {
        case TrendDirection::Rising: return "rising";
        case TrendDirection::Falling: return "falling";
        case TrendDirection::Stable: return "stable";
    }
    return "unknown";
}

inline std::string to_string(StationStatus status) {
    switch (status) {
        case StationStatus::Active: return "active";
        case StationStatus::Maintenance: return "maintenance";
        case StationStatus::Offline: return "offline";
        case StationStatus::Decommissioned: return "decommissioned";
    }
    return "unknown";
}

inline std::string to_string(SensorType type) {
    switch (type) {
        case SensorType::Temperature: return "temperature";
        case SensorType::Wind: return "wind";
        case SensorType::Humidity: return "humidity";
        case SensorType::Pressure: return "pressure";
        case SensorType::Precipitation: return "precipitation";
        case SensorType::CloudCover: return "cloud cover";
        case SensorType::Visibility: return "visibility";
        case SensorType::UvIndex: return "uv index";
        case SensorType::AirQuality: return "air quality";
    }
    return "unknown";
}

inline std::string to_string(SensorStatus status) {
    switch (status) {
        case SensorStatus::Active: return "active";
        case SensorStatus::Calibrating: return "calibrating";
        case SensorStatus::Faulty: return "faulty";
        case SensorStatus::Retired: return "retired";
    }
    return "unknown";
}

inline std::string to_string(ReadingQuality quality) {
    switch (quality) {
        case ReadingQuality::Good: return "good";
        case ReadingQuality::Suspect: return "suspect";
        case ReadingQuality::Bad: return "bad";
    }
    return "unknown";
}

inline std::string to_string(ModelRunStatus status) {
    switch (status) {
        case ModelRunStatus::Pending: return "pending";
        case ModelRunStatus::Running: return "running";
        case ModelRunStatus::Completed: return "completed";
        case ModelRunStatus::Failed: return "failed";
    }
    return "unknown";
}
