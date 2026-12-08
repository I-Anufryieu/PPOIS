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

class InvalidStationException : public WeatherException {
public:
    explicit InvalidStationException(const std::string& message);
};

class SensorUnavailableException : public WeatherException {
public:
    explicit SensorUnavailableException(const std::string& message);
};

class DuplicateStationException : public WeatherException {
public:
    explicit DuplicateStationException(const std::string& message);
};

class InvalidForecastException : public WeatherException {
public:
    explicit InvalidForecastException(const std::string& message);
};

class ForecastUnavailableException : public WeatherException {
public:
    explicit ForecastUnavailableException(const std::string& message);
};

class InvalidAlertException : public WeatherException {
public:
    explicit InvalidAlertException(const std::string& message);
};

class InvalidReportException : public WeatherException {
public:
    explicit InvalidReportException(const std::string& message);
};
