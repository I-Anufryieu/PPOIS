#pragma once

#include "DateRange.hpp"
#include "GeoLocation.hpp"

#include <string>

class Report {
public:
    Report(std::string title, GeoLocation location, DateRange period);
    virtual ~Report() = default;

    virtual std::string summary() const = 0;
    std::string describe() const;

    const std::string& title() const;
    const GeoLocation& location() const;
    const DateRange& period() const;

private:
    std::string title_;
    GeoLocation location_;
    DateRange period_;
};
