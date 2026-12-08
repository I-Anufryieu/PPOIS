#pragma once

#include "RiskLevel.hpp"

#include <string>

class AirQuality {
public:
    explicit AirQuality(int air_quality_index);

    std::string category() const;
    RiskLevel health_risk() const;
    bool is_healthy() const;

    int air_quality_index() const;

private:
    int air_quality_index_;
};
