#include "Forecast.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <utility>

Forecast::Forecast(GeoLocation location, std::string model_name, Timestamp issued_at)
    : location_(std::move(location)), model_name_(std::move(model_name)),
      issued_at_(issued_at) {
    if (model_name_.empty()) {
        throw InvalidForecastException("Название модели прогноза не может быть пустым");
    }
}

bool Forecast::add_day(const ForecastDay& day) {
    for (const auto& existing : days_) {
        if (existing.period().start() == day.period().start()) {
            return false;
        }
    }
    if (days_.size() >= static_cast<std::size_t>(MAX_FORECAST_DAYS)) {
        throw InvalidForecastException("Превышено максимальное число дней прогноза");
    }
    days_.push_back(day);
    return true;
}

const ForecastDay& Forecast::day_at(Timestamp moment) const {
    for (const auto& day : days_) {
        if (day.contains(moment)) {
            return day;
        }
    }
    throw ForecastUnavailableException("Нет прогноза на заданное время");
}

double Forecast::temperature_at(Timestamp moment) const {
    return day_at(moment).point_at(moment).temperature().celsius();
}

bool Forecast::covers(const DateRange& range) const {
    bool start_covered = false;
    bool end_covered = false;
    for (const auto& day : days_) {
        if (day.contains(range.start())) {
            start_covered = true;
        }
        if (day.contains(range.end())) {
            end_covered = true;
        }
    }
    return start_covered && end_covered;
}

double Forecast::average_temperature() const {
    double sum = 0.0;
    std::size_t count = 0;
    for (const auto& day : days_) {
        for (const auto& point : day.points()) {
            sum += point.temperature().celsius();
            ++count;
        }
    }
    if (count == 0) {
        throw ForecastUnavailableException("В прогнозе нет точек");
    }
    return sum / static_cast<double>(count);
}

std::string Forecast::describe() const {
    return location_.name() + " " + model_name_ + ": " +
           std::to_string(day_count()) + " days";
}

const GeoLocation& Forecast::location() const {
    return location_;
}

const std::string& Forecast::model_name() const {
    return model_name_;
}

Timestamp Forecast::issued_at() const {
    return issued_at_;
}

const std::vector<ForecastDay>& Forecast::days() const {
    return days_;
}

std::size_t Forecast::day_count() const {
    return days_.size();
}
