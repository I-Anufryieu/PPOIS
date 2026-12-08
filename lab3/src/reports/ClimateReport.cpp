#include "ClimateReport.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <utility>

ClimateReport::ClimateReport(std::string title, GeoLocation location,
                             DateRange period, double normal_temperature_c,
                             double normal_precipitation_mm)
    : Report(std::move(title), std::move(location), period),
      normal_temperature_c_(normal_temperature_c),
      normal_precipitation_mm_(normal_precipitation_mm) {
    if (!std::isfinite(normal_temperature_c_) ||
        normal_temperature_c_ < ABSOLUTE_ZERO_C ||
        normal_temperature_c_ > MAX_TEMPERATURE_C) {
        throw InvalidReportException(
            "Нормальная температура климата вне допустимого диапазона");
    }
    if (!std::isfinite(normal_precipitation_mm_) ||
        normal_precipitation_mm_ < MIN_PRECIPITATION_MM ||
        normal_precipitation_mm_ > MAX_CLIMATE_PRECIPITATION_MM) {
        throw InvalidReportException(
            "Нормальное количество осадков вне допустимого диапазона");
    }
}

double ClimateReport::normal_temperature_c() const {
    return normal_temperature_c_;
}

double ClimateReport::normal_precipitation_mm() const {
    return normal_precipitation_mm_;
}

double ClimateReport::temperature_deviation(const Temperature& observed) const {
    return observed.celsius() - normal_temperature_c_;
}

std::string ClimateReport::classify(const Temperature& observed) const {
    const double deviation = temperature_deviation(observed);
    if (deviation > CLIMATE_NORMAL_DEVIATION_C) {
        return "above normal";
    }
    if (deviation < -CLIMATE_NORMAL_DEVIATION_C) {
        return "below normal";
    }
    return "normal";
}

std::string ClimateReport::summary() const {
    std::ostringstream stream;
    stream << "normal " << std::fixed << std::setprecision(1)
           << normal_temperature_c_ << " C, " << normal_precipitation_mm_
           << " mm";
    return stream.str();
}
