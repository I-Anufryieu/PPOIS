#pragma once

#include <cstddef>
#include <string>
#include <vector>

class ReportStatistics {
public:
    explicit ReportStatistics(std::vector<double> values);

    std::size_t count() const;
    double minimum() const;
    double maximum() const;
    double average() const;
    double median() const;
    double standard_deviation() const;
    double range() const;
    std::string describe() const;

    const std::vector<double>& values() const;

private:
    std::vector<double> values_;
};
