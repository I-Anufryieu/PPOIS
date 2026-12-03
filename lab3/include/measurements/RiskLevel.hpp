#pragma once

#include <string>

enum class RiskLevel {
    Low,
    Moderate,
    High,
    VeryHigh,
    Extreme
};

inline std::string to_string(RiskLevel level) {
    switch (level) {
        case RiskLevel::Low: return "low";
        case RiskLevel::Moderate: return "moderate";
        case RiskLevel::High: return "high";
        case RiskLevel::VeryHigh: return "very high";
        case RiskLevel::Extreme: return "extreme";
    }
    return "unknown";
}   
