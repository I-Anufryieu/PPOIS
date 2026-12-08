#include "ReportStatistics.hpp"

#include "WeatherExceptions.hpp"

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <numeric>
#include <sstream>
#include <utility>

ReportStatistics::ReportStatistics(std::vector<double> values)
    : values_(std::move(values)) {
    if (values_.empty()) {
        throw InvalidReportException(
            "Статистика не может быть построена по пустому набору");
    }
    for (const double value : values_) {
        if (!std::isfinite(value)) {
            throw InvalidReportException(
                "Значение статистики должно быть конечным числом");
        }
    }
    std::sort(values_.begin(), values_.end());
}

std::size_t ReportStatistics::count() const {
    return values_.size();
}

double ReportStatistics::minimum() const {
    return values_.front();
}

double ReportStatistics::maximum() const {
    return values_.back();
}

double ReportStatistics::average() const {
    const double sum = std::accumulate(values_.begin(), values_.end(), 0.0);
    return sum / static_cast<double>(values_.size());
}

double ReportStatistics::median() const {
    const std::size_t middle = values_.size() / 2;
    if (values_.size() % 2 == 0) {
        return (values_[middle - 1] + values_[middle]) / 2.0;
    }
    return values_[middle];
}

double ReportStatistics::standard_deviation() const {
    const double mean = average();
    double squared_sum = 0.0;
    for (const double value : values_) {
        const double difference = value - mean;
        squared_sum += difference * difference;
    }
    return std::sqrt(squared_sum / static_cast<double>(values_.size()));
}

double ReportStatistics::range() const {
    return maximum() - minimum();
}

std::string ReportStatistics::describe() const {
    std::ostringstream stream;
    stream << values_.size() << " values, " << std::fixed
           << std::setprecision(1) << "avg=" << average()
           << ", min=" << minimum() << ", max=" << maximum();
    return stream.str();
}

const std::vector<double>& ReportStatistics::values() const {
    return values_;
}
