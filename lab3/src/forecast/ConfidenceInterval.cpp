#include "ConfidenceInterval.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <cmath>
#include <iomanip>
#include <sstream>

ConfidenceInterval::ConfidenceInterval(double lower, double upper, double confidence)
    : lower_(lower), upper_(upper), confidence_(confidence) {
    if (!std::isfinite(lower_) || !std::isfinite(upper_)) {
        throw InvalidForecastException("Границы интервала должны быть числами");
    }
    if (lower_ > upper_) {
        throw InvalidForecastException("Нижняя граница интервала больше верхней");
    }
    if (!std::isfinite(confidence_) || confidence_ <= MIN_CONFIDENCE_LEVEL ||
        confidence_ > MAX_CONFIDENCE_LEVEL) {
        throw InvalidForecastException("Доверительный уровень должен быть в диапазоне (0, 1]");
    }
}

double ConfidenceInterval::width() const {
    return upper_ - lower_;
}

double ConfidenceInterval::midpoint() const {
    return (lower_ + upper_) / 2.0;
}

bool ConfidenceInterval::contains(double value) const {
    return std::isfinite(value) && value >= lower_ && value <= upper_;
}

ConfidenceInterval ConfidenceInterval::narrow(double factor) const {
    if (!std::isfinite(factor) || factor <= 0.0 || factor > 1.0) {
        throw InvalidForecastException("Коэффициент сужения должен быть в диапазоне (0, 1]");
    }
    const double center = midpoint();
    const double half_width = width() / 2.0 * factor;
    return ConfidenceInterval(center - half_width, center + half_width, confidence_);
}

std::string ConfidenceInterval::describe() const {
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(1) << "[" << lower_ << ", " << upper_
           << "] at " << std::lround(confidence_ * PERCENT_SCALE) << "%";
    return stream.str();
}

double ConfidenceInterval::lower() const {
    return lower_;
}

double ConfidenceInterval::upper() const {
    return upper_;
}

double ConfidenceInterval::confidence() const {
    return confidence_;
}
