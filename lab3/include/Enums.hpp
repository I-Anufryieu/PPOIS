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

enum class AlertSeverity {
    Info,
    Advisory,
    Watch,
    Warning,
    Emergency
};

enum class ChannelType {
    Email,
    Sms,
    Push,
    Webhook
};

enum class ComparisonOperator {
    GreaterThan,
    GreaterOrEqual,
    LessThan,
    LessOrEqual,
    Equal
};

enum class NotificationStatus {
    Pending,
    Delivered,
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

inline std::string to_string(AlertSeverity severity) {
    switch (severity) {
        case AlertSeverity::Info: return "info";
        case AlertSeverity::Advisory: return "advisory";
        case AlertSeverity::Watch: return "watch";
        case AlertSeverity::Warning: return "warning";
        case AlertSeverity::Emergency: return "emergency";
    }
    return "unknown";
}

inline std::string to_string(ChannelType type) {
    switch (type) {
        case ChannelType::Email: return "email";
        case ChannelType::Sms: return "sms";
        case ChannelType::Push: return "push";
        case ChannelType::Webhook: return "webhook";
    }
    return "unknown";
}

inline std::string to_string(ComparisonOperator comparison) {
    switch (comparison) {
        case ComparisonOperator::GreaterThan: return ">";
        case ComparisonOperator::GreaterOrEqual: return ">=";
        case ComparisonOperator::LessThan: return "<";
        case ComparisonOperator::LessOrEqual: return "<=";
        case ComparisonOperator::Equal: return "==";
    }
    return "unknown";
}

inline std::string to_string(NotificationStatus status) {
    switch (status) {
        case NotificationStatus::Pending: return "pending";
        case NotificationStatus::Delivered: return "delivered";
        case NotificationStatus::Failed: return "failed";
    }
    return "unknown";
}
