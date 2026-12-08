#include "WeatherExceptions.hpp"

WeatherException::WeatherException(const std::string& message)
    : std::runtime_error(message) {}

InvalidCoordinatesException::InvalidCoordinatesException(const std::string& message)
    : WeatherException(message) {}

InvalidTimeZoneException::InvalidTimeZoneException(const std::string& message)
    : WeatherException(message) {}

InvalidDateRangeException::InvalidDateRangeException(const std::string& message)
    : WeatherException(message) {}

InvalidMeasurementException::InvalidMeasurementException(const std::string& message)
    : WeatherException(message) {}

InvalidStationException::InvalidStationException(const std::string& message)
    : WeatherException(message) {}

SensorUnavailableException::SensorUnavailableException(const std::string& message)
    : WeatherException(message) {}

DuplicateStationException::DuplicateStationException(const std::string& message)
    : WeatherException(message) {}

InvalidForecastException::InvalidForecastException(const std::string& message)
    : WeatherException(message) {}

ForecastUnavailableException::ForecastUnavailableException(const std::string& message)
    : WeatherException(message) {}

InvalidAlertException::InvalidAlertException(const std::string& message)
    : WeatherException(message) {}

InvalidReportException::InvalidReportException(const std::string& message)
    : WeatherException(message) {}
