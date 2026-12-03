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
