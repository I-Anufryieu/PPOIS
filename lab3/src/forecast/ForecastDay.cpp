#include "ForecastDay.hpp"

#include "WeatherExceptions.hpp"

#include <algorithm>
#include <iomanip>
#include <limits>
#include <sstream>
#include <utility>

ForecastDay::ForecastDay(DateRange period)
    : period_(std::move(period)) {}

bool ForecastDay::add_point(const ForecastPoint& point) {
    if (!period_.contains(point.valid_at())) {
        throw InvalidForecastException("Точка прогноза выходит за пределы суток");
    }
    for (const auto& existing : points_) {
        if (existing.valid_at() == point.valid_at()) {
            return false;
        }
    }
    points_.push_back(point);
    return true;
}

bool ForecastDay::contains(Timestamp moment) const {
    return period_.contains(moment);
}

const ForecastPoint& ForecastDay::point_at(Timestamp moment) const {
    for (const auto& point : points_) {
        if (point.is_valid_at(moment)) {
            return point;
        }
    }
    throw ForecastUnavailableException("Нет точки прогноза на заданное время");
}

double ForecastDay::min_temperature() const {
    if (points_.empty()) {
        throw ForecastUnavailableException("В сутках нет точек прогноза");
    }
    double minimum = std::numeric_limits<double>::max();
    for (const auto& point : points_) {
        minimum = std::min(minimum, point.temperature().celsius());
    }
    return minimum;
}

double ForecastDay::max_temperature() const {
    if (points_.empty()) {
        throw ForecastUnavailableException("В сутках нет точек прогноза");
    }
    double maximum = std::numeric_limits<double>::lowest();
    for (const auto& point : points_) {
        maximum = std::max(maximum, point.temperature().celsius());
    }
    return maximum;
}

double ForecastDay::average_temperature() const {
    if (points_.empty()) {
        throw ForecastUnavailableException("В сутках нет точек прогноза");
    }
    double sum = 0.0;
    for (const auto& point : points_) {
        sum += point.temperature().celsius();
    }
    return sum / static_cast<double>(points_.size());
}

bool ForecastDay::precipitation_expected() const {
    for (const auto& point : points_) {
        if (point.precipitation_expected()) {
            return true;
        }
    }
    return false;
}

std::string ForecastDay::describe() const {
    std::ostringstream stream;
    stream << points_.size() << " points";
    if (!points_.empty()) {
        stream << ", " << std::fixed << std::setprecision(1)
               << min_temperature() << ".." << max_temperature() << " C";
    }
    return stream.str();
}

const DateRange& ForecastDay::period() const {
    return period_;
}

const std::vector<ForecastPoint>& ForecastDay::points() const {
    return points_;
}

std::size_t ForecastDay::point_count() const {
    return points_.size();
}
