#pragma once

#include "RiskLevel.hpp"

#include <string>

class UvIndex {
public:
    explicit UvIndex(double value);

    RiskLevel risk_level() const;
    bool is_harmful() const;
    std::string protection_advice() const;

    double value() const;

private:
    double value_;
};
