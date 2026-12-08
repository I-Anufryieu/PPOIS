#pragma once

#include <string>

class CloudCover {
public:
    explicit CloudCover(double percent);

    int oktas() const;
    std::string classify() const;
    bool is_clear() const;
    bool is_overcast() const;

    double percent() const;

private:
    double percent_;
};
