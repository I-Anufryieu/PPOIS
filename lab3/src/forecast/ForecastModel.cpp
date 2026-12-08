#include "ForecastModel.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <utility>

ForecastModel::ForecastModel(std::string name, std::string version,
                             double resolution_km, int max_horizon_days,
                             double expected_error_c, std::string provider)
    : name_(std::move(name)), version_(std::move(version)),
      resolution_km_(resolution_km), max_horizon_days_(max_horizon_days),
      expected_error_c_(expected_error_c), provider_(std::move(provider)) {
    if (name_.empty()) {
        throw InvalidForecastException("Название модели прогноза не может быть пустым");
    }
    if (version_.empty()) {
        throw InvalidForecastException("Версия модели прогноза не может быть пустой");
    }
    if (!std::isfinite(resolution_km_) ||
        resolution_km_ < MIN_MODEL_RESOLUTION_KM ||
        resolution_km_ > MAX_MODEL_RESOLUTION_KM) {
        throw InvalidForecastException(
            "Разрешение модели прогноза вне допустимого диапазона");
    }
    if (max_horizon_days_ < 1 || max_horizon_days_ > MAX_FORECAST_DAYS) {
        throw InvalidForecastException(
            "Горизонт модели прогноза вне допустимого диапазона");
    }
    if (!std::isfinite(expected_error_c_) || expected_error_c_ < 0.0 ||
        expected_error_c_ > MAX_MODEL_EXPECTED_ERROR_C) {
        throw InvalidForecastException(
            "Ожидаемая ошибка модели прогноза вне допустимого диапазона");
    }
}

bool ForecastModel::covers(const DateRange& range) const {
    return range.duration_hours() <=
           static_cast<double>(max_horizon_days_ * HOURS_PER_DAY);
}

std::string ForecastModel::full_name() const {
    return name_ + " " + version_;
}

std::string ForecastModel::describe() const {
    std::ostringstream stream;
    stream << full_name() << ", " << std::fixed << std::setprecision(1)
           << resolution_km_ << " km, " << max_horizon_days_ << " days, +/-"
           << expected_error_c_ << " C";
    if (!provider_.empty()) {
        stream << ", by " << provider_;
    }
    return stream.str();
}

const std::string& ForecastModel::name() const {
    return name_;
}

const std::string& ForecastModel::version() const {
    return version_;
}

double ForecastModel::resolution_km() const {
    return resolution_km_;
}

int ForecastModel::max_horizon_days() const {
    return max_horizon_days_;
}

double ForecastModel::expected_error_c() const {
    return expected_error_c_;
}

const std::string& ForecastModel::provider() const {
    return provider_;
}
