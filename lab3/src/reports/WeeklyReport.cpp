#include "WeeklyReport.hpp"

#include "Constants.hpp"
#include "WeatherExceptions.hpp"

#include <algorithm>
#include <iomanip>
#include <limits>
#include <sstream>
#include <utility>

WeeklyReport::WeeklyReport(std::string title, GeoLocation location,
                           DateRange period)
    : Report(std::move(title), std::move(location), period) {}

bool WeeklyReport::add_day(const ForecastDay& day) {
    for (const auto& existing : days_) {
        if (existing.period().start() == day.period().start()) {
            return false;
        }
    }
    if (days_.size() >= static_cast<std::size_t>(DAYS_PER_WEEK)) {
        throw InvalidReportException("Недельный отчёт уже содержит максимум дней");
    }
    if (!period().overlaps(day.period())) {
        throw InvalidReportException("День прогноза выходит за период отчёта");
    }
    days_.push_back(day);
    return true;
}

std::size_t WeeklyReport::day_count() const {
    return days_.size();
}

std::size_t WeeklyReport::point_count() const {
    std::size_t count = 0;
    for (const auto& day : days_) {
        count += day.point_count();
    }
    return count;
}

double WeeklyReport::min_temperature() const {
    double minimum = std::numeric_limits<double>::max();
    std::size_t count = 0;
    for (const auto& day : days_) {
        for (const auto& point : day.points()) {
            minimum = std::min(minimum, point.temperature().celsius());
            ++count;
        }
    }
    if (count == 0) {
        throw InvalidReportException("В недельном отчёте нет данных");
    }
    return minimum;
}

double WeeklyReport::max_temperature() const {
    double maximum = std::numeric_limits<double>::lowest();
    std::size_t count = 0;
    for (const auto& day : days_) {
        for (const auto& point : day.points()) {
            maximum = std::max(maximum, point.temperature().celsius());
            ++count;
        }
    }
    if (count == 0) {
        throw InvalidReportException("В недельном отчёте нет данных");
    }
    return maximum;
}

double WeeklyReport::average_temperature() const {
    double sum = 0.0;
    std::size_t count = 0;
    for (const auto& day : days_) {
        for (const auto& point : day.points()) {
            sum += point.temperature().celsius();
            ++count;
        }
    }
    if (count == 0) {
        throw InvalidReportException("В недельном отчёте нет данных");
    }
    return sum / static_cast<double>(count);
}

std::size_t WeeklyReport::precipitation_days() const {
    std::size_t count = 0;
    for (const auto& day : days_) {
        if (day.precipitation_expected()) {
            ++count;
        }
    }
    return count;
}

std::string WeeklyReport::summary() const {
    if (days_.empty()) {
        return "0 days";
    }
    if (point_count() == 0) {
        return std::to_string(days_.size()) + " days, no data";
    }
    std::ostringstream stream;
    stream << days_.size() << " days, " << std::fixed << std::setprecision(1)
           << min_temperature() << ".." << max_temperature() << " C, "
           << precipitation_days() << " wet days";
    return stream.str();
}

const std::vector<ForecastDay>& WeeklyReport::days() const {
    return days_;
}
