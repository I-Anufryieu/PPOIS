#pragma once

#include <stdexcept>
#include <string>

class WeatherException : public std::runtime_error {
public:
    explicit WeatherException(const std::string& message);
};

class InvalidCoordinatesException : public WeatherException {
public:
    explicit InvalidCoordinatesException(const std::string& message);
};

class InvalidTimeZoneException : public WeatherException {
public:
    explicit InvalidTimeZoneException(const std::string& message);
};

class InvalidDateRangeException : public WeatherException {
public:
    explicit InvalidDateRangeException(const std::string& message);
};

class InvalidMeasurementException : public WeatherException {
public:
    explicit InvalidMeasurementException(const std::string& message);
};
