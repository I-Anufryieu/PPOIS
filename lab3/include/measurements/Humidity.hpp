#pragma once

#include <string>

class Temperature;

class Humidity {
public:
    explicit Humidity(double percent);

    double dew_point(const Temperature& temperature) const;
    double absolute_humidity(const Temperature& temperature) const;
    bool is_comfortable() const;
    std::string classify() const;

    double percent() const;

private:
    double percent_;
};
