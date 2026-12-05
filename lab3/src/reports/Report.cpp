#include "Report.hpp"

#include "WeatherExceptions.hpp"

#include <utility>

Report::Report(std::string title, GeoLocation location, DateRange period)
    : title_(std::move(title)), location_(std::move(location)), period_(period) {
    if (title_.empty()) {
        throw InvalidReportException("Название отчёта не может быть пустым");
    }
}

std::string Report::describe() const {
    return title_ + ": " + summary();
}

const std::string& Report::title() const {
    return title_;
}

const GeoLocation& Report::location() const {
    return location_;
}

const DateRange& Report::period() const {
    return period_;
}
