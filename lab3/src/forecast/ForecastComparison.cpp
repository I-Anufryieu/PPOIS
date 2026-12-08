#include "ForecastComparison.hpp"

#include "Forecast.hpp"
#include "ForecastDay.hpp"
#include "ForecastPoint.hpp"
#include "GeoLocation.hpp"
#include "Temperature.hpp"
#include "WeatherExceptions.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <sstream>

ForecastComparison::ForecastComparison(const Forecast& first, const Forecast& second) {
    if (first.location().distance_to(second.location()) >
        FORECAST_COMPARISON_RADIUS_KM) {
        throw InvalidForecastException(
            "Нельзя сравнивать прогнозы для разных локаций");
    }

    for (const auto& day : first.days()) {
        for (const auto& point : day.points()) {
            try {
                const double other = second.temperature_at(point.valid_at());
                differences_.push_back(point.temperature().celsius() - other);
            } catch (const ForecastUnavailableException&) {
                continue;
            }
        }
    }

    if (differences_.empty()) {
        throw ForecastUnavailableException("У прогнозов нет общих точек");
    }
}

std::size_t ForecastComparison::shared_point_count() const {
    return differences_.size();
}

double ForecastComparison::average_difference() const {
    double sum = 0.0;
    for (const double difference : differences_) {
        sum += difference;
    }
    return sum / static_cast<double>(differences_.size());
}

double ForecastComparison::mean_absolute_difference() const {
    double sum = 0.0;
    for (const double difference : differences_) {
        sum += std::abs(difference);
    }
    return sum / static_cast<double>(differences_.size());
}

double ForecastComparison::max_difference() const {
    double maximum = 0.0;
    for (const double difference : differences_) {
        maximum = std::max(maximum, std::abs(difference));
    }
    return maximum;
}

double ForecastComparison::agreement_ratio(double tolerance_c) const {
    if (!std::isfinite(tolerance_c) || tolerance_c < 0.0) {
        throw InvalidForecastException("Допуск прогноза не может быть отрицательным");
    }
    std::size_t within = 0;
    for (const double difference : differences_) {
        if (std::abs(difference) <= tolerance_c) {
            ++within;
        }
    }
    return static_cast<double>(within) / static_cast<double>(differences_.size());
}

std::string ForecastComparison::describe() const {
    std::ostringstream stream;
    stream << shared_point_count() << " shared points, mean diff " << std::fixed
           << std::setprecision(1) << average_difference() << " C, max diff "
           << max_difference() << " C, agreement " << std::setprecision(0)
           << agreement_ratio() * PERCENT_SCALE << "%";
    return stream.str();
}
