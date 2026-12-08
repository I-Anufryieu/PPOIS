#include "Report.hpp"

#include "WeatherExceptions.hpp"

#include <utility>

Report::Report(std::string title, GeoLocation location, DateRange period,
               std::string author)
    : title_(std::move(title)), location_(std::move(location)), period_(period),
      author_(std::move(author)) {
    if (title_.empty()) {
        throw InvalidReportException("Название отчёта не может быть пустым");
    }
}

std::string Report::describe() const {
    std::string text = title_ + ": " + summary();
    if (!author_.empty()) {
        text += " (" + author_ + ")";
    }
    return text;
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

const std::string& Report::author() const {
    return author_;
}
