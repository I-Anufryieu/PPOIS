#pragma once

#include <string>

class Wind;

class Temperature {
public:
    explicit Temperature(double celsius);

    double to_fahrenheit() const;
    double to_kelvin() const;
    static Temperature from_fahrenheit(double fahrenheit);
    bool is_freezing() const;
    std::string classify() const;
    double feels_like(const Wind& wind) const;

    double celsius() const;

private:
    double celsius_;
};
