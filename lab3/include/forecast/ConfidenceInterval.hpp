#pragma once

#include <string>

class ConfidenceInterval {
public:
    ConfidenceInterval(double lower, double upper, double confidence);

    double width() const;
    double midpoint() const;
    bool contains(double value) const;
    ConfidenceInterval narrow(double factor) const;
    std::string describe() const;

    double lower() const;
    double upper() const;
    double confidence() const;

private:
    double lower_;
    double upper_;
    double confidence_;
};
