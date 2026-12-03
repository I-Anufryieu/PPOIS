#include "ForecastAccuracy.hpp"

#include "Forecast.hpp"
#include "SensorReading.hpp"
#include "WeatherExceptions.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

namespace {

double to_celsius(const SensorReading& reading) {
    if (reading.unit() == "C") {
        return reading.value();
    }
    if (reading.unit() == "F") {
        return (reading.value() - FAHRENHEIT_OFFSET) / FAHRENHEIT_SCALE;
    }
    throw InvalidMeasurementException(
        "Единица измерения температуры должна быть C или F");
}

}

ForecastAccuracy::ForecastAccuracy(const Forecast& forecast,
                                   const std::vector<SensorReading>& observations) {
    for (const auto& reading : observations) {
        if (reading.type() != SensorType::Temperature || !reading.is_usable()) {
            continue;
        }
        try {
            const double predicted = forecast.temperature_at(reading.taken_at());
            const double error = predicted - to_celsius(reading);
            errors_.push_back(error);
            magnitudes_.push_back(std::abs(error));
        } catch (const ForecastUnavailableException&) {
            continue;
        }
    }
    if (errors_.empty()) {
        throw ForecastUnavailableException(
            "Нет пригодных наблюдений для оценки точности прогноза");
    }
}

std::size_t ForecastAccuracy::sample_count() const {
    return errors_.size();
}

double ForecastAccuracy::mean_absolute_error() const {
    double sum = 0.0;
    for (const double magnitude : magnitudes_) {
        sum += magnitude;
    }
    return sum / static_cast<double>(magnitudes_.size());
}

double ForecastAccuracy::bias() const {
    double sum = 0.0;
    for (const double error : errors_) {
        sum += error;
    }
    return sum / static_cast<double>(errors_.size());
}

double ForecastAccuracy::within_tolerance_ratio(double tolerance_c) const {
    if (!std::isfinite(tolerance_c) || tolerance_c < 0.0) {
        throw InvalidForecastException("Допуск прогноза не может быть отрицательным");
    }
    std::size_t within = 0;
    for (const double magnitude : magnitudes_) {
        if (magnitude <= tolerance_c) {
            ++within;
        }
    }
    return static_cast<double>(within) / static_cast<double>(magnitudes_.size());
}

double ForecastAccuracy::score() const {
    const double raw = FORECAST_SCORE_MAX -
                       mean_absolute_error() * FORECAST_ACCURACY_SCORE_PER_DEGREE_C;
    return std::min(FORECAST_SCORE_MAX, std::max(FORECAST_SCORE_MIN, raw));
}

std::string ForecastAccuracy::grade() const {
    const double error = mean_absolute_error();
    if (error <= FORECAST_ACCURACY_EXCELLENT_C) {
        return "excellent";
    }
    if (error <= FORECAST_ACCURACY_GOOD_C) {
        return "good";
    }
    if (error <= FORECAST_ACCURACY_FAIR_C) {
        return "fair";
    }
    return "poor";
}

std::string ForecastAccuracy::describe() const {
    std::ostringstream stream;
    stream << sample_count() << " samples, MAE " << std::fixed << std::setprecision(1)
           << mean_absolute_error() << " C, bias " << bias() << " C, " << grade();
    return stream.str();
}
