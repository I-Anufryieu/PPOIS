#include "ForecastTrend.hpp"

#include "Constants.hpp"
#include "Forecast.hpp"
#include "ForecastDay.hpp"
#include "WeatherExceptions.hpp"

#include <cmath>
#include <iomanip>
#include <sstream>
#include <vector>

namespace {

std::vector<double> daily_averages(const Forecast& forecast) {
    std::vector<double> averages;
    for (const auto& day : forecast.days()) {
        if (day.point_count() == 0) {
            continue;
        }
        averages.push_back(day.average_temperature());
    }
    return averages;
}

}

ForecastTrend::ForecastTrend(const Forecast& forecast)
    : direction_(TrendDirection::Stable), delta_c_(0.0), rate_per_day_(0.0),
      sample_count_(0) {
    const std::vector<double> averages = daily_averages(forecast);
    sample_count_ = averages.size();
    if (sample_count_ < 2) {
        throw ForecastUnavailableException(
            "Для оценки тренда нужно минимум два дня с прогнозом");
    }

    delta_c_ = averages.back() - averages.front();
    rate_per_day_ = delta_c_ / static_cast<double>(sample_count_ - 1);

    if (delta_c_ > FORECAST_TREND_THRESHOLD_C) {
        direction_ = TrendDirection::Rising;
    } else if (delta_c_ < -FORECAST_TREND_THRESHOLD_C) {
        direction_ = TrendDirection::Falling;
    }
}

TrendDirection ForecastTrend::direction() const {
    return direction_;
}

double ForecastTrend::delta_c() const {
    return delta_c_;
}

double ForecastTrend::rate_per_day() const {
    return rate_per_day_;
}

bool ForecastTrend::is_significant() const {
    return std::abs(delta_c_) > FORECAST_TREND_THRESHOLD_C;
}

std::size_t ForecastTrend::sample_count() const {
    return sample_count_;
}

std::string ForecastTrend::describe() const {
    std::ostringstream stream;
    stream << to_string(direction_) << " " << std::fixed << std::setprecision(1)
           << std::abs(delta_c_) << " C over " << sample_count_ << " days";
    return stream.str();
}
